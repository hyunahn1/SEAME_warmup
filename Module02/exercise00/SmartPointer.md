# Smart Pointer: 심층 분석

## 목차
1. [메모리 할당 메커니즘과 스마트 포인터](#1-메모리-할당-메커니즘과-스마트-포인터)
2. [메모리 누수 (Memory Leak)](#2-메모리-누수-memory-leak)
3. [댕글링 포인터 (Dangling Pointer)](#3-댕글링-포인터-dangling-pointer)
4. [스마트 포인터의 내부 메커니즘](#4-스마트-포인터의-내부-메커니즘)
5. [Reference Counting과 Atomic Operations](#5-reference-counting과-atomic-operations)
6. [Control Block의 메모리 레이아웃](#6-control-block의-메모리-레이아웃)
7. [순환 참조와 weak_ptr](#7-순환-참조와-weak_ptr)
8. [Type Erasure와 Custom Deleter](#8-type-erasure와-custom-deleter)
9. [Move Semantics와 Perfect Forwarding](#9-move-semantics와-perfect-forwarding)
10. [Thread Safety와 메모리 모델](#10-thread-safety와-메모리-모델)
11. [성능 분석 및 최적화](#11-성능-분석-및-최적화)
12. [실전 구현](#12-실전-구현)
13. [안티패턴과 Best Practices](#13-안티패턴과-best-practices)

---

## 1. 메모리 할당 메커니즘과 스마트 포인터

### 1.1 메모리 할당의 계층 구조

#### User Space Level
```
malloc()/new
    ↓
Heap Manager (ptmalloc2, jemalloc, tcmalloc)
    ↓
System Calls (brk/sbrk, mmap/munmap)
```

#### Kernel Space Level
```
System Call Handler
    ↓
VMA (Virtual Memory Area) 등록
    ↓
Lazy Allocation (물리 메모리는 아직 할당 안됨)
    ↓
Page Fault (실제 접근 시)
    ↓
Physical Frame Allocation
    ↓
Page Table Entry Update
```

### 1.2 가상 메모리 할당 과정

#### 1단계: 가상 주소 공간 요청
```c
void* ptr = malloc(1024);
```
- 프로세스의 힙 영역에서 가용 공간 탐색
- Arena 구조에서 적절한 bin 선택 (ptmalloc2의 경우)
- 공간 부족 시: `brk()` 또는 `mmap()` 시스템 콜

#### 2단계: 커널의 VMA 등록
```c
// 커널 내부 (의사 코드)
struct vm_area_struct *vma = kmalloc(sizeof(*vma));
vma->vm_start = 0x7fff00000000;
vma->vm_end = 0x7fff00001000;
vma->vm_flags = VM_READ | VM_WRITE;
vma->vm_page_prot = PAGE_SHARED;
```
- `task_struct`의 `mm_struct`에 새로운 VMA 추가
- **아직 물리 메모리는 할당되지 않음** (Lazy Allocation)
- 페이지 테이블의 Present Bit = 0

#### 3단계: 페이지 폴트와 물리 할당
```c
// 첫 접근 시
*ptr = 42;  // 페이지 폴트 발생!
```

**MMU의 동작:**
1. 가상 주소를 페이지 테이블로 변환 시도
2. Present Bit = 0 감지
3. CPU 인터럽트 발생 (Exception #14: Page Fault)

**커널의 페이지 폴트 핸들러:**
```c
// do_page_fault() 의사 코드
if (vma_lookup(address)) {
    struct page *page = alloc_pages(GFP_KERNEL, 0);
    unsigned long pfn = page_to_pfn(page);
    
    // 페이지 테이블 업데이트
    pte_t *pte = get_pte(address);
    set_pte(pte, pfn | _PAGE_PRESENT | _PAGE_RW);
    
    flush_tlb();  // TLB 무효화
}
```

### 1.3 스마트 포인터가 해결하는 문제

#### 문제 1: 수동 메모리 관리의 복잡성
```cpp
void problematic_function() {
    char* buffer = new char[1024];
    
    if (some_condition) {
        // 메모리 누수! delete를 호출하지 않음
        return;
    }
    
    process(buffer);
    
    if (error_occurs) {
        // 또 다른 메모리 누수 경로
        throw std::runtime_error("Error");
    }
    
    delete[] buffer;  // 정상 경로에서만 실행됨
}
```

#### 해결책: RAII (Resource Acquisition Is Initialization)
```cpp
void smart_function() {
    std::unique_ptr<char[]> buffer(new char[1024]);
    
    if (some_condition) {
        return;  // buffer는 자동으로 해제됨
    }
    
    process(buffer.get());
    
    if (error_occurs) {
        throw std::runtime_error("Error");  // 스택 언와인딩 시 자동 해제
    }
    
    // 명시적 delete 불필요
}
```

---

## 2. 메모리 누수 (Memory Leak)

### 2.1 정의: 가상-물리 매핑의 고아(Orphaned) 상태

**현상:**
- 프로세스 내 모든 포인터(Reference)가 소실
- 해당 가상 메모리 페이지에 접근 불가능

**시스템 관점:**
```
페이지 테이블 상태:
Virtual Address: 0x7fff12345000
PTE Flags: Present=1, RW=1, User=1
Physical Frame: 0x1234 (여전히 유효)

문제: 프로세스는 이 주소를 더 이상 알지 못함
```

### 2.2 커널 관점에서의 메모리 누수

#### 페이지 프레임 회수 불가
```c
// 커널의 페이지 회수 알고리즘 (의사 코드)
void reclaim_pages() {
    for_each_page_in_lru_list(page) {
        if (page->_mapcount == 0) {
            // 이 페이지를 매핑한 프로세스가 없음
            free_page(page);
        } else {
            // 메모리 누수된 페이지: _mapcount > 0
            // 회수 불가능!
        }
    }
}
```

#### 시스템 전체 영향
```
1. 가용 물리 메모리 감소
   ↓
2. Page Cache 축소 (성능 저하)
   ↓
3. Swap 빈도 증가
   ↓
4. Thrashing 현상
   ↓
5. OOM Killer 발동
```

### 2.3 메모리 누수의 유형

#### Type 1: Direct Leak (직접 누수)
```cpp
void direct_leak() {
    int* ptr = new int(42);
    ptr = nullptr;  // 메모리 주소 소실!
    // 해당 int는 영원히 회수 불가
}
```

**메모리 상태:**
```
Heap:
[allocated: 4 bytes] ← 접근 불가능
```

#### Type 2: Indirect Leak (간접 누수)
```cpp
struct Node {
    int data;
    Node* next;
};

void indirect_leak() {
    Node* head = new Node{1, new Node{2, new Node{3, nullptr}}};
    head = nullptr;  // 전체 연결 리스트 누수!
}
```

**메모리 상태:**
```
Heap:
[Node1] → [Node2] → [Node3] → nullptr
   ↑
접근 불가능 (head가 nullptr)
```

#### Type 3: Cyclic Leak (순환 참조 누수)
```cpp
struct Node {
    std::shared_ptr<Node> next;
    std::weak_ptr<Node> prev;  // 이렇게 해야 함!
};

void cyclic_leak() {
    auto node1 = std::make_shared<Node>();
    auto node2 = std::make_shared<Node>();
    
    node1->next = node2;
    node2->next = node1;  // 순환 참조!
    
    // 함수 종료 시 node1, node2의 reference count는 여전히 1
    // 메모리 누수!
}
```

### 2.4 탐지 도구의 동작 원리

#### Valgrind (Memcheck)
```
1. Binary Instrumentation:
   - 모든 메모리 할당/해제 함수 후킹
   - Shadow Memory 사용하여 상태 추적

2. Heap Block 상태 머신:
   Undefined → Allocated → Valid → Freed
   
3. 프로그램 종료 시:
   - Allocated 상태로 남은 블록 탐지
   - 해당 블록의 할당 stack trace 보고
```

#### AddressSanitizer (ASan)
```cpp
// 컴파일러가 삽입하는 코드
void* ptr = malloc(size);
__asan_register_allocation(ptr, size, stack_trace);

// 프로그램 종료 시
__asan_check_leaks();
```

**Shadow Memory Encoding:**
```
실제 메모리 8 bytes → Shadow Memory 1 byte

0xFF: 8 bytes 모두 할당되었으나 해제 안됨 (잠재적 누수)
0x00-0x07: N bytes 할당됨
0xFD: Freed
```

---

## 3. 댕글링 포인터 (Dangling Pointer)

### 3.1 정의: 무효한 PTE를 가리키는 가상 주소

**상태 다이어그램:**
```
1. 할당:
   ptr → [Valid Object] (PTE: Present=1, PFN=0x1234)

2. 해제:
   ptr → [Freed Memory] (PTE: Present=0 또는 재할당됨)
   
3. 접근:
   *ptr  // Undefined Behavior!
```

### 3.2 Use-After-Free (UAF) 시나리오

#### Scenario 1: OS에 반납된 경우
```cpp
int* ptr = new int(42);
delete ptr;

// 페이지 테이블 상태:
// PTE의 Present Bit = 0

*ptr = 100;  // 페이지 폴트!
// do_page_fault() → SIGSEGV
```

**커널의 시그널 전달:**
```c
// 의사 코드
void do_page_fault(unsigned long address) {
    struct vm_area_struct *vma = find_vma(current->mm, address);
    
    if (!vma || address < vma->vm_start) {
        // Invalid memory access
        force_sig_fault(SIGSEGV, SEGV_MAPERR, address);
    }
}
```

#### Scenario 2: 재할당된 경우 (가장 위험)
```cpp
struct Foo {
    int sensitive_data;
    void (*func_ptr)();
};

Foo* ptr1 = new Foo{42, &legitimate_function};
delete ptr1;

// 같은 메모리 위치에 다른 객체 할당
char* ptr2 = new char[sizeof(Foo)];
strcpy(ptr2, user_input);  // 공격자의 입력

// 댕글링 포인터 접근
ptr1->func_ptr();  // 공격자가 제어하는 주소로 점프!
```

**메모리 레이아웃:**
```
Time 1:
[Foo object] ← ptr1
  0x00: sensitive_data (42)
  0x08: func_ptr (&legitimate_function)

Time 2 (after delete):
[Free chunk in bin]

Time 3 (재할당):
[char array] ← ptr2 (동일 주소!)
  0x00: 'A' 'A' 'A' 'A' ...
  0x08: 공격자 제어 값 (shellcode 주소)

Time 4:
ptr1->func_ptr()  // 0x08 위치의 값으로 점프
                  // = 공격자의 shellcode 실행!
```

### 3.3 Double-Free 취약점

```cpp
char* ptr = (char*)malloc(128);
free(ptr);
free(ptr);  // Double-free!
```

**힙 손상 메커니즘:**
```
Heap Manager의 Free List:

정상:
bins[7] → [chunk A] → [chunk B] → NULL

Double-free 후:
bins[7] → [chunk X] → [chunk X] → ...
          ↑_____________________|
          (순환 구조 형성)

다음 malloc() 호출 시:
- 같은 청크를 두 번 반환 가능
- Metadata 손상
- Arbitrary write primitive
```

### 3.4 댕글링 포인터 탐지

#### Static Analysis
```cpp
// Clang Static Analyzer
void foo() {
    int* ptr = new int(42);
    delete ptr;
    *ptr = 100;  // warning: use of memory after it is freed
}
```

#### Runtime Detection (ASan)
```cpp
// ASan이 삽입하는 코드
void* ptr = malloc(size);
__asan_register_allocation(ptr, size);

free(ptr);
__asan_register_deallocation(ptr);
__asan_poison_memory_region(ptr, size);  // Shadow memory 표시

// 접근 시
*ptr = value;
if (__asan_region_is_poisoned(ptr, sizeof(*ptr))) {
    __asan_report_error("heap-use-after-free");
}
```

**Shadow Memory Encoding:**
```
0xFD: Heap freed memory
접근 시 즉시 에러 보고
```

---

## 4. 스마트 포인터의 내부 메커니즘

### 4.1 unique_ptr: 소유권의 유일성

#### 기본 구조
```cpp
template<typename T, typename Deleter = std::default_delete<T>>
class unique_ptr {
private:
    T* ptr_;
    [[no_unique_address]] Deleter deleter_;  // EBO 최적화
    
public:
    // Move-only semantic
    unique_ptr(unique_ptr&& other) noexcept 
        : ptr_(std::exchange(other.ptr_, nullptr))
        , deleter_(std::move(other.deleter_)) {}
    
    // Copy 금지
    unique_ptr(const unique_ptr&) = delete;
    unique_ptr& operator=(const unique_ptr&) = delete;
    
    ~unique_ptr() {
        if (ptr_) deleter_(ptr_);
    }
};
```

#### Empty Base Optimization (EBO)
```cpp
// Deleter가 빈 클래스인 경우
struct MyDeleter {
    void operator()(int* p) { delete p; }
};

// 메모리 레이아웃:
unique_ptr<int, MyDeleter> ptr;
sizeof(ptr) == sizeof(void*)  // Deleter는 공간을 차지하지 않음!

// vs.

unique_ptr<int, std::function<void(int*)>> ptr2;
sizeof(ptr2) == sizeof(void*) + sizeof(std::function<...>)  // 32+ bytes
```

### 4.2 shared_ptr: 참조 카운팅

#### 기본 구조
```cpp
template<typename T>
class shared_ptr {
private:
    T* ptr_;                      // 실제 객체 포인터
    control_block* control_;      // 참조 카운트 + 메타데이터
    
public:
    shared_ptr(const shared_ptr& other) noexcept
        : ptr_(other.ptr_)
        , control_(other.control_) {
        if (control_) {
            control_->add_ref();  // Atomic increment
        }
    }
    
    ~shared_ptr() {
        if (control_) {
            control_->release();  // Atomic decrement
        }
    }
};
```

#### Control Block 구조
```cpp
struct control_block {
    std::atomic<long> strong_count;  // shared_ptr 개수
    std::atomic<long> weak_count;    // weak_ptr 개수
    
    virtual void destroy_object() = 0;    // 객체 소멸
    virtual void destroy_control() = 0;   // 컨트롤 블록 소멸
    virtual void* get_deleter(const std::type_info&) = 0;
};
```

### 4.3 weak_ptr: 순환 참조 방지

```cpp
template<typename T>
class weak_ptr {
private:
    T* ptr_;
    control_block* control_;
    
public:
    shared_ptr<T> lock() const noexcept {
        // Atomic operation으로 strong_count 증가 시도
        if (control_ && control_->add_ref_if_not_zero()) {
            return shared_ptr<T>(ptr_, control_);
        }
        return shared_ptr<T>();  // 이미 소멸됨
    }
    
    bool expired() const noexcept {
        return !control_ || control_->strong_count == 0;
    }
};
```

---

## 5. Reference Counting과 Atomic Operations

### 5.1 Atomic Increment/Decrement

#### x86-64 어셈블리 레벨
```cpp
void add_ref() {
    strong_count.fetch_add(1, std::memory_order_relaxed);
}
```

**생성되는 어셈블리:**
```asm
; atomic fetch_add
lock incq (%rdi)    ; LOCK prefix로 원자성 보장
```

**LOCK prefix의 동작:**
1. CPU는 메모리 버스를 잠금 (Bus Lock) 또는
2. 캐시 라인을 독점 (Cache Lock - 더 효율적)

#### Compare-And-Swap (CAS)
```cpp
bool add_ref_if_not_zero() {
    long old_count = strong_count.load(std::memory_order_relaxed);
    do {
        if (old_count == 0) return false;
    } while (!strong_count.compare_exchange_weak(
        old_count, old_count + 1,
        std::memory_order_acquire,
        std::memory_order_relaxed
    ));
    return true;
}
```

**CAS 어셈블리 (x86-64):**
```asm
.retry:
    mov   rax, [rdi]        ; old_count를 rax에 로드
    test  rax, rax          ; 0인지 확인
    jz    .failed           ; 0이면 실패
    lea   rcx, [rax+1]      ; rcx = old_count + 1
    lock cmpxchg [rdi], rcx ; atomic compare-and-exchange
    jne   .retry            ; 실패 시 재시도
    mov   eax, 1            ; return true
    ret
.failed:
    xor   eax, eax          ; return false
    ret
```

### 5.2 Memory Ordering (메모리 순서)

#### Acquire-Release Semantics
```cpp
// Thread 1
shared_ptr<Foo> ptr = std::make_shared<Foo>();
ptr->data = 42;
global_ptr.store(ptr, std::memory_order_release);  // Release

// Thread 2
shared_ptr<Foo> ptr = global_ptr.load(std::memory_order_acquire);  // Acquire
if (ptr) {
    assert(ptr->data == 42);  // 항상 참!
}
```

**메모리 순서 보장:**
```
Thread 1:
  data = 42;              ← (1) 모든 쓰기 작업
  --- Release Barrier ---
  strong_count++;         ← (2) atomic 증가

Thread 2:
  strong_count 읽기       ← (3) atomic 읽기
  --- Acquire Barrier ---
  data 읽기               ← (4) 모든 읽기 작업
  
Happens-Before 관계: (1) → (2) → (3) → (4)
```

#### shared_ptr의 메모리 순서 전략
```cpp
// 복사 생성자
shared_ptr(const shared_ptr& r) {
    ptr_ = r.ptr_;
    control_ = r.control_;
    if (control_) {
        // Relaxed: 단순 카운트 증가, 순서 불필요
        control_->strong_count.fetch_add(1, std::memory_order_relaxed);
    }
}

// 소멸자
~shared_ptr() {
    if (control_) {
        // Release: 이전의 모든 메모리 작업이 완료되어야 함
        if (control_->strong_count.fetch_sub(1, std::memory_order_release) == 1) {
            // Acquire: 객체 소멸 전에 모든 변경사항을 볼 수 있어야 함
            std::atomic_thread_fence(std::memory_order_acquire);
            delete ptr_;
        }
    }
}
```

### 5.3 Cache Coherency Protocol

#### MESI Protocol (Modified, Exclusive, Shared, Invalid)
```
CPU0 Cache:          CPU1 Cache:          Memory:
[Invalid]            [Invalid]            count = 1

CPU0 read:
[Shared: 1]          [Invalid]            count = 1

CPU1 read:
[Shared: 1]          [Shared: 1]          count = 1

CPU0 write (count++):
[Modified: 2]        [Invalid]            count = 1
  ↓                      ↓
Bus transaction: Invalidate message → CPU1

CPU1 read:
[Shared: 2]          [Shared: 2]          count = 2
  ↓                      ↓
CPU0 writes back to memory
```

#### Cache Line Bouncing
```cpp
struct BadDesign {
    std::atomic<int> counter1;  // Cache line 1
    std::atomic<int> counter2;  // 같은 cache line!
};

// Thread 1: counter1을 계속 증가
// Thread 2: counter2를 계속 증가
// 결과: 캐시 라인이 두 CPU 사이를 계속 왕복 (성능 저하)
```

**해결책: False Sharing 방지**
```cpp
struct GoodDesign {
    alignas(64) std::atomic<int> counter1;  // Cache line 1
    char padding[64 - sizeof(std::atomic<int>)];
    alignas(64) std::atomic<int> counter2;  // Cache line 2
};
```

---

## 6. Control Block의 메모리 레이아웃

### 6.1 shared_ptr vs make_shared

#### 방법 1: shared_ptr<T>(new T)
```cpp
shared_ptr<Foo> ptr(new Foo(args));
```

**메모리 레이아웃:**
```
Heap Allocation 1:
┌─────────────────┐
│   Foo object    │  sizeof(Foo)
└─────────────────┘

Heap Allocation 2:
┌─────────────────┐
│ Control Block   │
│  - strong_count │
│  - weak_count   │
│  - deleter      │
│  - allocator    │
└─────────────────┘

총 2번의 heap allocation
```

#### 방법 2: make_shared<T>(args)
```cpp
shared_ptr<Foo> ptr = std::make_shared<Foo>(args);
```

**메모리 레이아웃:**
```
Heap Allocation 1:
┌─────────────────┐
│ Control Block   │
│  - strong_count │
│  - weak_count   │
│  - deleter      │
│  - allocator    │
├─────────────────┤
│   Foo object    │  <- 같은 메모리 블록!
└─────────────────┘

총 1번의 heap allocation
```

**장점:**
1. 메모리 할당 1회 (캐시 효율성 향상)
2. 메모리 단편화 감소
3. 생성 속도 향상

**단점:**
1. weak_ptr이 존재하는 한 전체 메모리 블록 유지
2. Custom deleter 사용 불가

### 6.2 Control Block의 상세 구조

```cpp
template<typename T, typename Deleter, typename Allocator>
struct control_block_impl : control_block_base {
    std::atomic<long> strong_count_;
    std::atomic<long> weak_count_;
    
    // Type-erased deleter
    [[no_unique_address]] Deleter deleter_;
    [[no_unique_address]] Allocator allocator_;
    
    T* ptr_;  // 실제 객체 포인터
    
    void destroy_object() override {
        if (ptr_) {
            deleter_(ptr_);
            ptr_ = nullptr;
        }
    }
    
    void destroy_control() override {
        using AllocTraits = std::allocator_traits<Allocator>;
        AllocTraits::deallocate(allocator_, this, 1);
    }
    
    void* get_deleter(const std::type_info& ti) override {
        if (ti == typeid(Deleter)) {
            return &deleter_;
        }
        return nullptr;
    }
};
```

### 6.3 make_shared의 내부 구현

```cpp
template<typename T>
struct control_block_with_object : control_block_base {
    std::atomic<long> strong_count_;
    std::atomic<long> weak_count_;
    
    // Object storage (aligned)
    alignas(T) unsigned char storage_[sizeof(T)];
    
    T* get_object_ptr() {
        return std::launder(reinterpret_cast<T*>(storage_));
    }
    
    void destroy_object() override {
        get_object_ptr()->~T();  // 소멸자만 호출
        // 메모리는 아직 해제 안됨 (weak_ptr이 존재할 수 있음)
    }
    
    void destroy_control() override {
        delete this;  // 전체 블록 해제
    }
};

template<typename T, typename... Args>
shared_ptr<T> make_shared(Args&&... args) {
    auto* control = new control_block_with_object<T>();
    control->strong_count_ = 1;
    control->weak_count_ = 1;  // strong_count의 암시적 weak reference
    
    // Placement new로 객체 생성
    new (control->storage_) T(std::forward<Args>(args)...);
    
    return shared_ptr<T>(control->get_object_ptr(), control);
}
```

### 6.4 Alignment와 Padding

```cpp
struct AlignmentExample {
    char a;           // 1 byte
    // 7 bytes padding
    long long b;      // 8 bytes (8-byte aligned)
    char c;           // 1 byte
    // 7 bytes padding
};
// sizeof(AlignmentExample) == 24 bytes

// Control block도 동일한 alignment 규칙 적용
struct ControlBlock {
    alignas(alignof(std::max_align_t)) char header[32];
    alignas(T) char object_storage[sizeof(T)];
};
```

---

## 7. 순환 참조와 weak_ptr

### 7.1 순환 참조 문제

```cpp
struct Node {
    std::shared_ptr<Node> next;
    std::shared_ptr<Node> prev;  // 문제!
    int data;
};

void create_cycle() {
    auto node1 = std::make_shared<Node>();
    auto node2 = std::make_shared<Node>();
    
    node1->next = node2;  // node2의 strong_count = 2
    node2->prev = node1;  // node1의 strong_count = 2
    
    // 함수 종료
    // node1의 로컬 shared_ptr 소멸 → strong_count = 1
    // node2의 로컬 shared_ptr 소멸 → strong_count = 1
    // 둘 다 0이 되지 않음 → 메모리 누수!
}
```

**참조 카운트 추적:**
```
생성 직후:
node1: strong=1, weak=0
node2: strong=1, weak=0

node1->next = node2 후:
node1: strong=1, weak=0
node2: strong=2, weak=0  (로컬 ptr + node1->next)

node2->prev = node1 후:
node1: strong=2, weak=0  (로컬 ptr + node2->prev)
node2: strong=2, weak=0

함수 종료 (로컬 ptr 소멸):
node1: strong=1, weak=0  (node2->prev만 남음)
node2: strong=1, weak=0  (node1->next만 남음)

결과: 둘 다 해제되지 않음!
```

### 7.2 weak_ptr로 순환 참조 해결

```cpp
struct Node {
    std::shared_ptr<Node> next;    // 강한 참조
    std::weak_ptr<Node> prev;      // 약한 참조
    int data;
};

void no_cycle() {
    auto node1 = std::make_shared<Node>();
    auto node2 = std::make_shared<Node>();
    
    node1->next = node2;  // node2의 strong_count = 2
    node2->prev = node1;  // node1의 weak_count = 1 (strong_count는 변화 없음!)
    
    // 함수 종료
    // node1의 로컬 shared_ptr 소멸 → strong_count = 0 → 객체 소멸
    // node2의 로컬 shared_ptr 소멸 → strong_count = 1 → 0 → 객체 소멸
}
```

**참조 카운트 추적:**
```
node1->next = node2 후:
node1: strong=1, weak=0
node2: strong=2, weak=0

node2->prev = node1 후:
node1: strong=1, weak=1  (weak_count 증가!)
node2: strong=2, weak=0

함수 종료:
node1: strong=0, weak=1
  → 객체 소멸, control block은 유지
  
node1 소멸로 인해 node1->next도 소멸:
node2: strong=1, weak=0

node2 로컬 ptr 소멸:
node2: strong=0, weak=0
  → 객체 및 control block 소멸
  
node2 소멸로 인해 node2->prev도 소멸:
node1 control block: strong=0, weak=0
  → control block 소멸
```

### 7.3 weak_ptr의 내부 동작

#### lock() 메서드의 원자적 구현
```cpp
shared_ptr<T> lock() const noexcept {
    if (!control_) return shared_ptr<T>();
    
    // Atomic CAS로 strong_count 증가 시도
    long old_count = control_->strong_count.load(std::memory_order_relaxed);
    do {
        if (old_count == 0) {
            // 이미 소멸됨
            return shared_ptr<T>();
        }
    } while (!control_->strong_count.compare_exchange_weak(
        old_count,
        old_count + 1,
        std::memory_order_acquire,
        std::memory_order_relaxed
    ));
    
    // 성공: strong_ptr 생성
    return shared_ptr<T>(ptr_, control_);
}
```

#### Race Condition 방지
```cpp
// Thread 1: 마지막 shared_ptr 소멸
~shared_ptr() {
    if (control_->strong_count.fetch_sub(1, std::memory_order_release) == 1) {
        // strong_count가 0이 됨
        delete ptr_;  // 객체 소멸
    }
}

// Thread 2: weak_ptr에서 lock() 시도
shared_ptr<T> ptr = weak.lock();

// CAS가 보장하는 것:
// - Thread 1이 strong_count를 0으로 만들기 전: lock() 성공
// - Thread 1이 strong_count를 0으로 만든 후: lock() 실패
// - 중간 상태 없음 (원자성 보장)
```

### 7.4 Control Block의 생명주기

```cpp
void control_block_lifecycle() {
    shared_ptr<int> strong = make_shared<int>(42);
    weak_ptr<int> weak = strong;
    
    // 상태: strong_count=1, weak_count=1
    // (weak_count의 1은 strong_count의 암시적 weak reference)
    
    strong.reset();
    
    // strong_count=0 → 객체 소멸 (int의 소멸자 호출)
    // weak_count=1 → control block은 유지!
    
    weak_ptr<int> weak2 = weak;  // weak_count=2
    
    weak.reset();   // weak_count=1
    weak2.reset();  // weak_count=0 → control block 소멸
}
```

**메모리 상태 변화:**
```
1. make_shared 후:
   [Control Block | int(42)]
   strong=1, weak=1

2. strong.reset() 후:
   [Control Block | (소멸됨)]
   strong=0, weak=1
   
   객체는 소멸되었지만 메모리는 유지됨

3. 모든 weak_ptr 소멸 후:
   (메모리 해제)
   strong=0, weak=0
```

---

## 8. Type Erasure와 Custom Deleter

### 8.1 Type Erasure의 필요성

```cpp
// 문제: 다른 타입의 deleters를 어떻게 하나의 shared_ptr 타입에 저장?
shared_ptr<FILE> f1(fopen("a.txt", "r"), fclose);
shared_ptr<FILE> f2(fopen("b.txt", "r"), [](FILE* f) { 
    fflush(f); 
    fclose(f); 
});

// f1과 f2의 타입은 동일: shared_ptr<FILE>
// 하지만 내부 deleter는 다름!
```

### 8.2 Virtual Function을 이용한 Type Erasure

```cpp
// Base class (type-erased)
class control_block_base {
public:
    std::atomic<long> strong_count;
    std::atomic<long> weak_count;
    
    virtual ~control_block_base() = default;
    virtual void destroy_object() = 0;
    virtual void destroy_control() = 0;
    virtual void* get_deleter(const std::type_info&) noexcept = 0;
};

// Derived class (type-specific)
template<typename T, typename Deleter, typename Allocator>
class control_block_impl : public control_block_base {
private:
    T* ptr_;
    [[no_unique_address]] Deleter deleter_;
    [[no_unique_address]] Allocator allocator_;
    
public:
    void destroy_object() override {
        deleter_(ptr_);  // 타입별 deleter 호출
    }
    
    void destroy_control() override {
        using AllocTraits = std::allocator_traits<Allocator>;
        using ControlAllocator = typename AllocTraits::template rebind_alloc<control_block_impl>;
        
        ControlAllocator alloc(allocator_);
        AllocTraits::destroy(alloc, this);
        AllocTraits::deallocate(alloc, this, 1);
    }
    
    void* get_deleter(const std::type_info& ti) noexcept override {
        if (ti == typeid(Deleter)) {
            return std::addressof(deleter_);
        }
        return nullptr;
    }
};
```

### 8.3 Custom Deleter 예제

#### 예제 1: 파일 핸들 관리
```cpp
struct FileDeleter {
    void operator()(FILE* fp) const {
        if (fp) {
            std::fflush(fp);
            std::fclose(fp);
            std::cout << "File closed\n";
        }
    }
};

shared_ptr<FILE> open_file(const char* filename) {
    FILE* fp = std::fopen(filename, "r");
    if (!fp) return nullptr;
    
    return shared_ptr<FILE>(fp, FileDeleter());
}
```

#### 예제 2: 배열 관리
```cpp
shared_ptr<int> arr(new int[100], [](int* p) {
    delete[] p;  // delete가 아닌 delete[] 사용
});

// C++17부터는 shared_ptr<T[]> 사용 가능
shared_ptr<int[]> arr2(new int[100]);  // 자동으로 delete[] 사용
```

#### 예제 3: 메모리 풀 통합
```cpp
class MemoryPool {
public:
    void* allocate(size_t size);
    void deallocate(void* ptr);
};

struct PoolDeleter {
    MemoryPool* pool;
    
    void operator()(void* ptr) const {
        pool->deallocate(ptr);
    }
};

shared_ptr<MyObject> create_from_pool(MemoryPool& pool) {
    void* mem = pool.allocate(sizeof(MyObject));
    MyObject* obj = new (mem) MyObject();
    
    return shared_ptr<MyObject>(obj, PoolDeleter{&pool});
}
```

### 8.4 Small Object Optimization (SOO)

```cpp
// Deleter가 작으면 힙 할당 없이 in-place 저장
template<typename T>
class optimized_control_block {
private:
    static constexpr size_t BUFFER_SIZE = 32;
    
    alignas(std::max_align_t) 
    unsigned char deleter_buffer_[BUFFER_SIZE];
    
    void (*deleter_func_)(void*, T*);  // Function pointer
    
public:
    template<typename Deleter>
    void set_deleter(Deleter&& del) {
        if constexpr (sizeof(Deleter) <= BUFFER_SIZE && 
                      std::is_trivially_copyable_v<Deleter>) {
            // Small object: in-place storage
            new (deleter_buffer_) Deleter(std::forward<Deleter>(del));
            deleter_func_ = [](void* buf, T* ptr) {
                (*reinterpret_cast<Deleter*>(buf))(ptr);
            };
        } else {
            // Large object: heap allocation
            Deleter* heap_del = new Deleter(std::forward<Deleter>(del));
            *reinterpret_cast<Deleter**>(deleter_buffer_) = heap_del;
            deleter_func_ = [](void* buf, T* ptr) {
                Deleter* d = *reinterpret_cast<Deleter**>(buf);
                (*d)(ptr);
                delete d;
            };
        }
    }
    
    void destroy_object(T* ptr) {
        deleter_func_(deleter_buffer_, ptr);
    }
};
```

---

## 9. Move Semantics와 Perfect Forwarding

### 9.1 unique_ptr의 Move-Only Semantic

```cpp
template<typename T, typename D = default_delete<T>>
class unique_ptr {
private:
    T* ptr_;
    D deleter_;
    
public:
    // Move constructor
    unique_ptr(unique_ptr&& other) noexcept
        : ptr_(std::exchange(other.ptr_, nullptr))
        , deleter_(std::forward<D>(other.deleter_)) {
        // other.ptr_는 이제 nullptr
    }
    
    // Move assignment
    unique_ptr& operator=(unique_ptr&& other) noexcept {
        if (this != &other) {
            reset();  // 기존 객체 소멸
            ptr_ = std::exchange(other.ptr_, nullptr);
            deleter_ = std::forward<D>(other.deleter_);
        }
        return *this;
    }
    
    // Copy 금지
    unique_ptr(const unique_ptr&) = delete;
    unique_ptr& operator=(const unique_ptr&) = delete;
};
```

**std::exchange의 역할:**
```cpp
template<typename T, typename U = T>
T exchange(T& obj, U&& new_value) {
    T old_value = std::move(obj);
    obj = std::forward<U>(new_value);
    return old_value;
}

// 사용 예:
unique_ptr<int> p1(new int(42));
unique_ptr<int> p2(std::move(p1));

// p1.ptr_ = std::exchange(p2.ptr_, nullptr)는:
// 1. old = p2.ptr_ (원본 포인터 저장)
// 2. p2.ptr_ = nullptr (원본 무효화)
// 3. p1.ptr_ = old (포인터 이동)
```

### 9.2 shared_ptr의 Move 최적화

```cpp
// Copy: Reference count 증가
shared_ptr(const shared_ptr& r) noexcept
    : ptr_(r.ptr_)
    , control_(r.control_) {
    if (control_) {
        control_->add_ref();  // Atomic increment (비용 발생)
    }
}

// Move: Reference count 변화 없음
shared_ptr(shared_ptr&& r) noexcept
    : ptr_(std::exchange(r.ptr_, nullptr))
    , control_(std::exchange(r.control_, nullptr)) {
    // Atomic operation 없음! (비용 절감)
}
```

**성능 비교:**
```cpp
std::vector<shared_ptr<BigObject>> vec;

// 비효율적: 복사 (atomic increment/decrement)
for (int i = 0; i < 1000000; ++i) {
    shared_ptr<BigObject> temp = make_shared<BigObject>();
    vec.push_back(temp);  // Copy
}

// 효율적: 이동 (atomic operation 없음)
for (int i = 0; i < 1000000; ++i) {
    shared_ptr<BigObject> temp = make_shared<BigObject>();
    vec.push_back(std::move(temp));  // Move
}
```

### 9.3 Perfect Forwarding in make_shared

```cpp
template<typename T, typename... Args>
shared_ptr<T> make_shared(Args&&... args) {
    // args를 완벽하게 전달 (lvalue는 lvalue로, rvalue는 rvalue로)
    auto* control = new control_block_with_object<T>();
    
    try {
        // Placement new + Perfect forwarding
        new (control->get_storage()) T(std::forward<Args>(args)...);
    } catch (...) {
        delete control;
        throw;
    }
    
    control->strong_count = 1;
    control->weak_count = 1;
    
    return shared_ptr<T>(control->get_object_ptr(), control);
}
```

**Perfect Forwarding의 중요성:**
```cpp
struct Widget {
    Widget(int x, std::string&& s)   // rvalue reference
        : x_(x), s_(std::move(s)) {}
    
    Widget(int x, const std::string& s)  // lvalue reference
        : x_(x), s_(s) {}
    
    int x_;
    std::string s_;
};

std::string str = "hello";

// lvalue를 lvalue로 전달 (복사)
auto w1 = make_shared<Widget>(42, str);

// rvalue를 rvalue로 전달 (이동)
auto w2 = make_shared<Widget>(42, std::move(str));

// 임시 객체를 rvalue로 전달 (이동)
auto w3 = make_shared<Widget>(42, "world");
```

### 9.4 RVO/NRVO와의 상호작용

```cpp
// Named Return Value Optimization (NRVO)
unique_ptr<BigObject> create_object() {
    unique_ptr<BigObject> ptr(new BigObject());
    // ... 초기화 ...
    return ptr;  // Move가 아닌 NRVO가 적용됨!
}

// 컴파일러는 다음과 같이 최적화:
void create_object(unique_ptr<BigObject>* result) {
    result->ptr_ = new BigObject();
    // ... 초기화 ...
    // return 없음: result에 직접 구성
}
```

**NRVO가 적용되지 않는 경우:**
```cpp
unique_ptr<BigObject> create_conditional(bool flag) {
    unique_ptr<BigObject> ptr1(new BigObject(1));
    unique_ptr<BigObject> ptr2(new BigObject(2));
    
    if (flag)
        return ptr1;  // Move 발생
    else
        return ptr2;  // Move 발생
    
    // 다른 return 경로 → NRVO 불가능
}
```

---

## 10. Thread Safety와 메모리 모델

### 10.1 shared_ptr의 Thread Safety 보장 범위

```cpp
shared_ptr<int> global_ptr = make_shared<int>(42);

// Thread 1
global_ptr = make_shared<int>(100);  // ❌ 안전하지 않음!

// Thread 2
int value = *global_ptr;  // ❌ 안전하지 않음!
```

**안전한 것:**
1. Control block의 reference count 조작
2. shared_ptr 객체 자체의 복사/이동

**안전하지 않은 것:**
1. shared_ptr 객체 자체에 대한 동시 쓰기
2. 가리키는 객체에 대한 동시 접근

### 10.2 Atomic Shared Ptr (C++20)

```cpp
// C++20 이전: 수동 동기화 필요
std::mutex mtx;
shared_ptr<int> global_ptr;

void thread1() {
    auto local_ptr = make_shared<int>(100);
    std::lock_guard<std::mutex> lock(mtx);
    global_ptr = local_ptr;
}

void thread2() {
    shared_ptr<int> local_ptr;
    {
        std::lock_guard<std::mutex> lock(mtx);
        local_ptr = global_ptr;
    }
    if (local_ptr) {
        int value = *local_ptr;
    }
}
```

```cpp
// C++20: atomic<shared_ptr<T>>
std::atomic<shared_ptr<int>> global_ptr;

void thread1() {
    global_ptr.store(make_shared<int>(100), std::memory_order_release);
}

void thread2() {
    auto local_ptr = global_ptr.load(std::memory_order_acquire);
    if (local_ptr) {
        int value = *local_ptr;
    }
}
```

### 10.3 메모리 모델과 Happens-Before

```cpp
// 예제: shared_ptr를 통한 데이터 전달
shared_ptr<Data> ptr;
std::atomic<bool> ready{false};

// Producer thread
void producer() {
    auto data = make_shared<Data>();
    data->value = 42;
    data->name = "test";
    
    ptr = data;  // (1)
    ready.store(true, std::memory_order_release);  // (2) Release
}

// Consumer thread
void consumer() {
    while (!ready.load(std::memory_order_acquire)) {  // (3) Acquire
        std::this_thread::yield();
    }
    
    assert(ptr->value == 42);  // (4) 항상 성공
    assert(ptr->name == "test");  // (5) 항상 성공
}
```

**Happens-Before 관계:**
```
(1) data 초기화
    ↓
(2) ready = true (Release)
    ↓ synchronizes-with
(3) ready == true (Acquire)
    ↓
(4) ptr 읽기

결론: (1) happens-before (4)
따라서 (4), (5)는 (1)의 모든 변경사항을 볼 수 있음
```

### 10.4 ABA Problem

```cpp
// Lock-free stack의 ABA 문제
template<typename T>
class LockFreeStack {
private:
    struct Node {
        T data;
        Node* next;
    };
    
    std::atomic<Node*> head_;
    
public:
    void push(const T& data) {
        Node* new_node = new Node{data, nullptr};
        new_node->next = head_.load(std::memory_order_relaxed);
        
        while (!head_.compare_exchange_weak(
            new_node->next, new_node,
            std::memory_order_release,
            std::memory_order_relaxed)) {
            // Retry
        }
    }
    
    bool pop(T& result) {
        Node* old_head = head_.load(std::memory_order_relaxed);
        
        do {
            if (!old_head) return false;
        } while (!head_.compare_exchange_weak(
            old_head, old_head->next,
            std::memory_order_acquire,
            std::memory_order_relaxed));
        
        result = old_head->data;
        delete old_head;  // ❌ ABA 문제 발생 가능!
        return true;
    }
};
```

**ABA 시나리오:**
```
초기: head → A → B → C

Thread 1: pop() 시작
  - old_head = A를 읽음
  - CAS 실행 전에 선점됨

Thread 2: 
  - pop() → A 제거, head = B
  - pop() → B 제거, head = C
  - push(A) → 같은 주소에 A 재할당! head = A

Thread 1: 재개
  - CAS(old_head=A, new_head=B)
  - head는 여전히 A이므로 CAS 성공!
  - head = B로 설정
  - 하지만 B는 이미 삭제됨! (Dangling pointer)
```

**해결책 1: Tagged Pointer**
```cpp
template<typename T>
class SafeLockFreeStack {
private:
    struct Node {
        T data;
        Node* next;
    };
    
    // 포인터 + 카운터를 atomic하게 관리
    struct TaggedPtr {
        Node* ptr;
        uintptr_t tag;  // ABA 방지용 카운터
        
        bool operator==(const TaggedPtr& other) const {
            return ptr == other.ptr && tag == other.tag;
        }
    };
    
    std::atomic<TaggedPtr> head_;
    
public:
    bool pop(T& result) {
        TaggedPtr old_head = head_.load(std::memory_order_relaxed);
        TaggedPtr new_head;
        
        do {
            if (!old_head.ptr) return false;
            new_head.ptr = old_head.ptr->next;
            new_head.tag = old_head.tag + 1;  // Tag 증가!
        } while (!head_.compare_exchange_weak(
            old_head, new_head,
            std::memory_order_acquire,
            std::memory_order_relaxed));
        
        result = old_head.ptr->data;
        delete old_head.ptr;
        return true;
    }
};
```

**해결책 2: Hazard Pointers**
```cpp
// 각 스레드가 "현재 사용 중인 포인터" 목록 유지
// 다른 스레드는 hazard pointer 목록에 있는 노드를 삭제하지 않음
class HazardPointerManager {
private:
    static constexpr int MAX_THREADS = 128;
    std::atomic<Node*> hazard_ptrs_[MAX_THREADS];
    
public:
    void set_hazard(int thread_id, Node* ptr) {
        hazard_ptrs_[thread_id].store(ptr, std::memory_order_release);
    }
    
    void clear_hazard(int thread_id) {
        hazard_ptrs_[thread_id].store(nullptr, std::memory_order_release);
    }
    
    bool is_hazardous(Node* ptr) {
        for (int i = 0; i < MAX_THREADS; ++i) {
            if (hazard_ptrs_[i].load(std::memory_order_acquire) == ptr) {
                return true;
            }
        }
        return false;
    }
};
```

---

## 11. 성능 분석 및 최적화

### 11.1 스마트 포인터의 오버헤드

#### 메모리 오버헤드
```cpp
// Raw pointer
int* raw_ptr = new int(42);
// 오버헤드: 0 bytes (포인터 자체: 8 bytes)

// unique_ptr
unique_ptr<int> u_ptr(new int(42));
// 오버헤드: 0 bytes (stateless deleter의 경우)
// sizeof(unique_ptr<int>) == 8 bytes

// unique_ptr with custom deleter
auto deleter = [](int* p) { delete p; };
unique_ptr<int, decltype(deleter)> u_ptr2(new int(42), deleter);
// sizeof(u_ptr2) == 16 bytes (포인터 8 + 람다 8)

// shared_ptr (new 사용)
shared_ptr<int> s_ptr(new int(42));
// sizeof(shared_ptr<int>) == 16 bytes (포인터 8 + control 8)
// Control block: 최소 24 bytes (strong_count 8 + weak_count 8 + vptr 8)
// 총 오버헤드: 24 bytes

// shared_ptr (make_shared 사용)
shared_ptr<int> s_ptr2 = make_shared<int>(42);
// sizeof(shared_ptr<int>) == 16 bytes
// Control block + 객체: 최소 28 bytes (24 + 4)
// 하지만 할당 횟수 1회 (캐시 효율성 향상)
```

#### 성능 벤치마크
```cpp
#include <benchmark/benchmark.h>

static void BM_RawPointer(benchmark::State& state) {
    for (auto _ : state) {
        int* ptr = new int(42);
        benchmark::DoNotOptimize(ptr);
        delete ptr;
    }
}

static void BM_UniquePtr(benchmark::State& state) {
    for (auto _ : state) {
        auto ptr = std::make_unique<int>(42);
        benchmark::DoNotOptimize(ptr);
    }
}

static void BM_SharedPtr_New(benchmark::State& state) {
    for (auto _ : state) {
        shared_ptr<int> ptr(new int(42));
        benchmark::DoNotOptimize(ptr);
    }
}

static void BM_SharedPtr_MakeShared(benchmark::State& state) {
    for (auto _ : state) {
        auto ptr = std::make_shared<int>(42);
        benchmark::DoNotOptimize(ptr);
    }
}

// 결과 (대략적):
// BM_RawPointer:         50 ns
// BM_UniquePtr:          50 ns (최적화로 raw와 동일)
// BM_SharedPtr_New:     120 ns (2회 할당 + atomic)
// BM_SharedPtr_MakeShared: 80 ns (1회 할당 + atomic)
```

### 11.2 Dereference 오버헤드

```cpp
// Raw pointer dereference
int value = *raw_ptr;
```
**어셈블리:**
```asm
mov rax, [raw_ptr]    ; 포인터 로드
mov eax, [rax]        ; 역참조
```

```cpp
// unique_ptr dereference
int value = *u_ptr;
```
**어셈블리:**
```asm
mov rax, [u_ptr]      ; 포인터 로드 (raw_ptr과 동일!)
mov eax, [rax]        ; 역참조
; 최적화로 인해 raw pointer와 완전히 동일
```

```cpp
// shared_ptr dereference
int value = *s_ptr;
```
**어셈블리:**
```asm
mov rax, [s_ptr]      ; 포인터 로드 (첫 8 bytes)
mov eax, [rax]        ; 역참조
; control block 포인터는 사용하지 않음
; 최적화로 인해 raw pointer와 동일
```

### 11.3 Copy/Move 비용

```cpp
// shared_ptr copy
void copy_benchmark() {
    shared_ptr<int> src = make_shared<int>(42);
    
    // 100만 번 복사
    for (int i = 0; i < 1000000; ++i) {
        shared_ptr<int> dst = src;  // Atomic increment
    }  // 루프 끝: Atomic decrement
}
```
**어셈블리:**
```asm
; Copy constructor
mov rax, [src]          ; ptr_ 복사
mov rdx, [src+8]        ; control_ 복사
mov [dst], rax
mov [dst+8], rdx
lock inc qword [rdx]    ; Atomic increment (비용 발생!)

; Destructor (루프 끝)
mov rdx, [dst+8]
lock dec qword [rdx]    ; Atomic decrement (비용 발생!)
```

```cpp
// shared_ptr move
void move_benchmark() {
    std::vector<shared_ptr<int>> vec;
    vec.reserve(1000000);
    
    for (int i = 0; i < 1000000; ++i) {
        shared_ptr<int> temp = make_shared<int>(i);
        vec.push_back(std::move(temp));  // Move (atomic 없음!)
    }
}
```
**어셈블리:**
```asm
; Move constructor
mov rax, [temp]         ; ptr_ 이동
mov rdx, [temp+8]       ; control_ 이동
mov [dst], rax
mov [dst+8], rdx
xor eax, eax
mov [temp], rax         ; temp 무효화
mov [temp+8], rax
; Atomic operation 없음!
```

### 11.4 Cache-Line Bouncing

```cpp
struct BadDesign {
    std::atomic<int> counter1;  // Cache line 1
    int dummy[14];              // 같은 cache line
    std::atomic<int> counter2;  // 같은 cache line!
};

BadDesign global;

// Thread 1: counter1 증가
void thread1() {
    for (int i = 0; i < 1000000; ++i) {
        global.counter1.fetch_add(1, std::memory_order_relaxed);
    }
}

// Thread 2: counter2 증가
void thread2() {
    for (int i = 0; i < 1000000; ++i) {
        global.counter2.fetch_add(1, std::memory_order_relaxed);
    }
}

// 결과: 캐시 라인이 두 CPU 사이를 계속 왕복
//       성능 저하 발생!
```

**해결책: Cache-line alignment**
```cpp
struct GoodDesign {
    alignas(64) std::atomic<int> counter1;  // Cache line 1
    char padding1[60];
    
    alignas(64) std::atomic<int> counter2;  // Cache line 2
    char padding2[60];
};

// 각 counter가 독립적인 cache line에 위치
// CPU 간 캐시 라인 경쟁 없음
```

### 11.5 Lock-Free vs Lock-Based

```cpp
// shared_ptr: Lock-free atomic operations
class shared_ptr_impl {
    void add_ref() {
        strong_count_.fetch_add(1, std::memory_order_relaxed);
        // Lock 없음, wait 없음
    }
};

// 일반적인 reference counting (mutex 사용)
class ref_counted_mutex {
    std::mutex mtx_;
    int count_;
    
    void add_ref() {
        std::lock_guard<std::mutex> lock(mtx_);
        ++count_;
        // 다른 스레드가 mutex를 잡고 있으면 대기
    }
};
```

**성능 비교 (멀티스레드):**
```
1 thread:  Lock-free ≈ Mutex-based
2 threads: Lock-free > Mutex-based (1.5x)
4 threads: Lock-free >> Mutex-based (3x)
8 threads: Lock-free >>> Mutex-based (5x)

이유: Mutex는 context switch와 scheduling overhead 발생
```

---

## 12. 실전 구현

### 12.1 간단한 unique_ptr 구현

```cpp
template<typename T>
class SimpleUniquePtr {
private:
    T* ptr_;
    
public:
    // Constructor
    explicit SimpleUniquePtr(T* ptr = nullptr) noexcept
        : ptr_(ptr) {}
    
    // Destructor
    ~SimpleUniquePtr() {
        delete ptr_;
    }
    
    // Move constructor
    SimpleUniquePtr(SimpleUniquePtr&& other) noexcept
        : ptr_(std::exchange(other.ptr_, nullptr)) {}
    
    // Move assignment
    SimpleUniquePtr& operator=(SimpleUniquePtr&& other) noexcept {
        if (this != &other) {
            delete ptr_;
            ptr_ = std::exchange(other.ptr_, nullptr);
        }
        return *this;
    }
    
    // Copy 금지
    SimpleUniquePtr(const SimpleUniquePtr&) = delete;
    SimpleUniquePtr& operator=(const SimpleUniquePtr&) = delete;
    
    // Operators
    T& operator*() const { return *ptr_; }
    T* operator->() const { return ptr_; }
    explicit operator bool() const { return ptr_ != nullptr; }
    
    // Modifiers
    T* get() const { return ptr_; }
    
    T* release() {
        return std::exchange(ptr_, nullptr);
    }
    
    void reset(T* ptr = nullptr) {
        delete ptr_;
        ptr_ = ptr;
    }
    
    void swap(SimpleUniquePtr& other) noexcept {
        std::swap(ptr_, other.ptr_);
    }
};
```

### 12.2 Intrusive Reference Counting

```cpp
// Intrusive: 객체 내부에 reference count 포함
class RefCounted {
private:
    mutable std::atomic<int> ref_count_{0};
    
protected:
    virtual ~RefCounted() = default;
    
public:
    void add_ref() const {
        ref_count_.fetch_add(1, std::memory_order_relaxed);
    }
    
    void release() const {
        if (ref_count_.fetch_sub(1, std::memory_order_acq_rel) == 1) {
            delete this;
        }
    }
    
    int use_count() const {
        return ref_count_.load(std::memory_order_relaxed);
    }
};

template<typename T>
class IntrusivePtr {
private:
    T* ptr_;
    
    void add_ref() {
        if (ptr_) ptr_->add_ref();
    }
    
    void release() {
        if (ptr_) ptr_->release();
    }
    
public:
    explicit IntrusivePtr(T* ptr = nullptr) : ptr_(ptr) {
        add_ref();
    }
    
    IntrusivePtr(const IntrusivePtr& other) : ptr_(other.ptr_) {
        add_ref();
    }
    
    ~IntrusivePtr() {
        release();
    }
    
    IntrusivePtr& operator=(const IntrusivePtr& other) {
        if (ptr_ != other.ptr_) {
            release();
            ptr_ = other.ptr_;
            add_ref();
        }
        return *this;
    }
    
    T& operator*() const { return *ptr_; }
    T* operator->() const { return ptr_; }
    T* get() const { return ptr_; }
};

// 사용 예
class MyObject : public RefCounted {
public:
    int data;
    MyObject(int d) : data(d) {}
};

void example() {
    IntrusivePtr<MyObject> ptr1(new MyObject(42));
    IntrusivePtr<MyObject> ptr2 = ptr1;
    // Control block 없음! 메모리 오버헤드 최소화
}
```

**Intrusive vs Non-intrusive 비교:**
```
Intrusive (IntrusivePtr):
[Object with ref_count] ← ptr
장점: 메모리 효율적 (control block 없음)
      캐시 친화적 (한 번의 메모리 접근)
단점: 객체 클래스 수정 필요
      weak_ptr 구현 어려움

Non-intrusive (shared_ptr):
[Object] + [Control Block] ← ptr
장점: 어떤 타입이든 사용 가능
      weak_ptr 지원
단점: 추가 메모리 할당
      캐시 미스 가능성
```

### 12.3 Copy-on-Write (COW) 포인터

```cpp
template<typename T>
class CowPtr {
private:
    shared_ptr<T> ptr_;
    
    void detach() {
        if (ptr_ && !ptr_.unique()) {
            // 다른 곳에서 참조 중 → 복사
            ptr_ = make_shared<T>(*ptr_);
        }
    }
    
public:
    explicit CowPtr(T* ptr = nullptr) : ptr_(ptr) {}
    
    CowPtr(const CowPtr&) = default;
    CowPtr& operator=(const CowPtr&) = default;
    
    // Read-only access (복사 불필요)
    const T& operator*() const { return *ptr_; }
    const T* operator->() const { return ptr_.get(); }
    
    // Write access (필요시 복사)
    T& write() {
        detach();
        return *ptr_;
    }
    
    T* write_ptr() {
        detach();
        return ptr_.get();
    }
};

// 사용 예
void cow_example() {
    CowPtr<std::string> ptr1(new std::string("hello"));
    CowPtr<std::string> ptr2 = ptr1;  // 공유 (복사 없음)
    
    std::cout << *ptr1;  // "hello" (read-only)
    std::cout << *ptr2;  // "hello" (read-only)
    
    ptr2.write() += " world";  // 이 시점에 복사 발생!
    
    std::cout << *ptr1;  // "hello"
    std::cout << *ptr2;  // "hello world"
}
```

### 12.4 Arena Allocator 통합

```cpp
class Arena {
private:
    struct Block {
        std::unique_ptr<Block> next;
        size_t used;
        size_t capacity;
        alignas(std::max_align_t) char data[];
    };
    
    std::unique_ptr<Block> current_;
    static constexpr size_t BLOCK_SIZE = 4096;
    
public:
    Arena() {
        allocate_block();
    }
    
    void* allocate(size_t size, size_t alignment) {
        size_t padding = (alignment - (current_->used % alignment)) % alignment;
        size_t required = padding + size;
        
        if (current_->used + required > current_->capacity) {
            allocate_block();
        }
        
        void* result = current_->data + current_->used + padding;
        current_->used += required;
        return result;
    }
    
private:
    void allocate_block() {
        auto* block = static_cast<Block*>(
            ::operator new(sizeof(Block) + BLOCK_SIZE)
        );
        block->next = std::move(current_);
        block->used = 0;
        block->capacity = BLOCK_SIZE;
        current_.reset(block);
    }
};

template<typename T>
class ArenaPtr {
private:
    T* ptr_;
    Arena* arena_;  // Arena는 소유하지 않음
    
public:
    template<typename... Args>
    static ArenaPtr<T> create(Arena& arena, Args&&... args) {
        void* mem = arena.allocate(sizeof(T), alignof(T));
        T* obj = new (mem) T(std::forward<Args>(args)...);
        return ArenaPtr<T>(obj, &arena);
    }
    
    ~ArenaPtr() {
        if (ptr_) {
            ptr_->~T();  // 소멸자만 호출
            // 메모리는 Arena가 일괄 해제
        }
    }
    
    T& operator*() const { return *ptr_; }
    T* operator->() const { return ptr_; }
    
private:
    ArenaPtr(T* ptr, Arena* arena) : ptr_(ptr), arena_(arena) {}
};

// 사용 예
void arena_example() {
    Arena arena;
    
    {
        auto ptr1 = ArenaPtr<std::string>::create(arena, "hello");
        auto ptr2 = ArenaPtr<std::vector<int>>::create(arena);
        
        // 개별 delete 불필요
    }  // 소멸자는 호출되지만 메모리는 해제 안됨
    
    // Arena 소멸 시 모든 메모리 일괄 해제
}
```

### 12.5 디버깅용 Instrumented Pointer

```cpp
template<typename T>
class DebugPtr {
private:
    T* ptr_;
    const char* file_;
    int line_;
    static std::mutex mutex_;
    static std::unordered_map<void*, std::pair<const char*, int>> allocations_;
    
public:
    DebugPtr(T* ptr, const char* file, int line)
        : ptr_(ptr), file_(file), line_(line) {
        if (ptr_) {
            std::lock_guard<std::mutex> lock(mutex_);
            allocations_[ptr_] = {file_, line_};
        }
    }
    
    ~DebugPtr() {
        if (ptr_) {
            std::lock_guard<std::mutex> lock(mutex_);
            allocations_.erase(ptr_);
            delete ptr_;
        }
    }
    
    DebugPtr(DebugPtr&& other) noexcept
        : ptr_(std::exchange(other.ptr_, nullptr))
        , file_(other.file_)
        , line_(other.line_) {}
    
    T& operator*() const {
        if (!ptr_) {
            throw std::runtime_error("Dereferencing null pointer");
        }
        return *ptr_;
    }
    
    T* operator->() const {
        if (!ptr_) {
            throw std::runtime_error("Dereferencing null pointer");
        }
        return ptr_;
    }
    
    static void print_leaks() {
        std::lock_guard<std::mutex> lock(mutex_);
        if (!allocations_.empty()) {
            std::cerr << "Memory leaks detected:\n";
            for (const auto& [ptr, loc] : allocations_) {
                std::cerr << "  " << ptr << " allocated at "
                          << loc.first << ":" << loc.second << "\n";
            }
        }
    }
};

#define MAKE_DEBUG_PTR(T, ...) \
    DebugPtr<T>(new T(__VA_ARGS__), __FILE__, __LINE__)

// 사용 예
void debug_example() {
    auto ptr1 = MAKE_DEBUG_PTR(int, 42);
    auto ptr2 = MAKE_DEBUG_PTR(std::string, "hello");
    
    // 프로그램 종료 시
    DebugPtr<int>::print_leaks();
}
```

---

## 13. 안티패턴과 Best Practices

### 13.1 안티패턴

#### 1. 같은 객체로부터 여러 개의 shared_ptr 생성
```cpp
// ❌ 잘못된 코드
int* raw = new int(42);
shared_ptr<int> ptr1(raw);
shared_ptr<int> ptr2(raw);  // 치명적 오류!

// ptr1 소멸 → delete raw
// ptr2 소멸 → delete raw (Double-free!)
```

#### 2. this로부터 shared_ptr 생성
```cpp
class Widget {
public:
    shared_ptr<Widget> get_shared() {
        return shared_ptr<Widget>(this);  // ❌ 잘못됨!
    }
};

void bad_example() {
    shared_ptr<Widget> ptr1 = make_shared<Widget>();
    shared_ptr<Widget> ptr2 = ptr1->get_shared();
    
    // ptr1과 ptr2는 독립적인 control block을 가짐!
    // 둘 중 하나가 소멸하면 객체 삭제 → 다른 하나는 dangling!
}
```

**올바른 방법: enable_shared_from_this**
```cpp
class Widget : public std::enable_shared_from_this<Widget> {
public:
    shared_ptr<Widget> get_shared() {
        return shared_from_this();  // ✅ 올바름
    }
};

void good_example() {
    shared_ptr<Widget> ptr1 = make_shared<Widget>();
    shared_ptr<Widget> ptr2 = ptr1->get_shared();
    
    // ptr1과 ptr2는 같은 control block 공유
}
```

**enable_shared_from_this의 동작 원리:**
```cpp
template<typename T>
class enable_shared_from_this {
private:
    mutable weak_ptr<T> weak_this_;
    
    template<typename U> friend class shared_ptr;
    
public:
    shared_ptr<T> shared_from_this() {
        return shared_ptr<T>(weak_this_);  // weak_ptr를 shared_ptr로 승격
    }
    
protected:
    ~enable_shared_from_this() = default;
};

// shared_ptr의 생성자가 자동으로 weak_this_ 설정
template<typename T>
shared_ptr<T>::shared_ptr(T* ptr) {
    // ...
    if constexpr (std::is_base_of_v<enable_shared_from_this<T>, T>) {
        ptr->weak_this_ = *this;  // weak_ptr 설정
    }
}
```

#### 3. 순환 참조
```cpp
// ❌ 메모리 누수
class Node {
public:
    shared_ptr<Node> parent;  // 부모도 strong reference
    shared_ptr<Node> left;
    shared_ptr<Node> right;
};

// ✅ 올바른 설계
class Node {
public:
    weak_ptr<Node> parent;    // 부모는 weak reference
    shared_ptr<Node> left;    // 자식은 strong reference
    shared_ptr<Node> right;
};
```

#### 4. shared_ptr 남용
```cpp
// ❌ 불필요한 shared_ptr 사용
class Scene {
    shared_ptr<Renderer> renderer_;  // Scene이 유일한 소유자인데 shared_ptr?
    shared_ptr<Camera> camera_;
public:
    void render() {
        renderer_->render(camera_);
    }
};

// ✅ 소유권이 명확하면 unique_ptr 사용
class Scene {
    unique_ptr<Renderer> renderer_;  // 명확한 소유권
    unique_ptr<Camera> camera_;
public:
    void render() {
        renderer_->render(camera_.get());  // 관찰만 하는 경우 raw pointer
    }
};
```

#### 5. new를 직접 사용
```cpp
// ❌ 예외 안전성 문제
void bad_function() {
    shared_ptr<Widget> ptr(new Widget());
    process(ptr, compute_value());  // compute_value()가 예외 던지면?
    // 메모리 누수 가능!
}

// 컴파일러가 다음 순서로 실행할 수 있음:
// 1. new Widget()
// 2. compute_value()  ← 예외 발생!
// 3. shared_ptr 생성자 (실행 안됨)

// ✅ make_shared 사용
void good_function() {
    auto ptr = make_shared<Widget>();
    process(ptr, compute_value());  // 안전!
}
```

### 13.2 Best Practices

#### 1. Factory 함수에서 스마트 포인터 반환
```cpp
// ✅ 소유권 이전이 명확
unique_ptr<Widget> create_widget() {
    auto widget = make_unique<Widget>();
    widget->initialize();
    return widget;  // Move (NRVO)
}

// ✅ 공유가 필요한 경우
shared_ptr<Resource> load_resource(const std::string& path) {
    static std::unordered_map<std::string, weak_ptr<Resource>> cache;
    
    // 캐시 확인
    auto it = cache.find(path);
    if (it != cache.end()) {
        if (auto resource = it->second.lock()) {
            return resource;  // 캐시 히트
        }
    }
    
    // 새로 로드
    auto resource = make_shared<Resource>(path);
    cache[path] = resource;  // weak_ptr로 캐싱
    return resource;
}
```

#### 2. 함수 매개변수로 전달
```cpp
// 관찰만 하는 경우: raw pointer 또는 reference
void process(const Widget* widget);  // nullable
void process(const Widget& widget);  // non-null

// 소유권을 가져가는 경우: unique_ptr by value
void take_ownership(unique_ptr<Widget> widget);

// 공유 소유권: shared_ptr by value
void share_ownership(shared_ptr<Widget> widget);

// 소유권에 관여하지 않으면서 참조만: const shared_ptr&
void observe_shared(const shared_ptr<Widget>& widget);

// ❌ 나쁜 예
void bad_design(shared_ptr<Widget>& widget);  // non-const reference는 혼란
```

#### 3. Aliasing Constructor 활용
```cpp
struct Config {
    std::string name;
    int value;
};

shared_ptr<Config> config = make_shared<Config>();
shared_ptr<std::string> name_ptr(config, &config->name);
shared_ptr<int> value_ptr(config, &config->value);

// name_ptr과 value_ptr은 config의 reference count를 공유
// config가 살아있는 한 name과 value도 안전하게 접근 가능
```

#### 4. shared_ptr<void>로 Type Erasure
```cpp
template<typename T>
shared_ptr<void> erase_type(T* ptr) {
    return shared_ptr<void>(ptr, [](void* p) {
        delete static_cast<T*>(p);  // 올바른 타입으로 삭제
    });
}

// 사용 예: 다양한 타입을 하나의 컨테이너에 저장
std::vector<shared_ptr<void>> resources;
resources.push_back(erase_type(new Texture()));
resources.push_back(erase_type(new Mesh()));
resources.push_back(erase_type(new Shader()));
// 컨테이너 소멸 시 모두 올바르게 삭제됨
```

#### 5. Custom Deleter로 RAII 확장
```cpp
// 파일 핸들
shared_ptr<FILE> open_file(const char* path) {
    return shared_ptr<FILE>(fopen(path, "r"), [](FILE* f) {
        if (f) {
            fflush(f);
            fclose(f);
        }
    });
}

// 소켓
shared_ptr<int> create_socket() {
    int fd = socket(AF_INET, SOCK_STREAM, 0);
    return shared_ptr<int>(new int(fd), [](int* pfd) {
        close(*pfd);
        delete pfd;
    });
}

// Mutex lock (RAII)
shared_ptr<void> scoped_lock(std::mutex& mtx) {
    mtx.lock();
    return shared_ptr<void>(nullptr, [&mtx](void*) {
        mtx.unlock();
    });
}
```

#### 6. 성능 최적화
```cpp
// ✅ 가능한 한 make_shared 사용
auto ptr = make_shared<Widget>();  // 1회 할당

// ✅ Move를 활용하여 atomic operation 최소화
vector<shared_ptr<Widget>> widgets;
for (int i = 0; i < 1000; ++i) {
    auto widget = make_shared<Widget>();
    widgets.push_back(std::move(widget));  // Move (atomic 없음)
}

// ✅ 로컬에서만 사용하는 경우 unique_ptr
void local_computation() {
    auto data = make_unique<BigData>();
    process(data.get());  // 소유권 이전 불필요
}

// ✅ 공유가 필요한 경우에만 shared_ptr로 변환
shared_ptr<BigData> share_if_needed(unique_ptr<BigData> data, bool share) {
    if (share) {
        return shared_ptr<BigData>(std::move(data));  // unique → shared
    } else {
        use_locally(std::move(data));
        return nullptr;
    }
}
```

---

## 14. 추가 학습 자료

### 논문 및 표준 문서
1. **N2976** - shared_ptr proposal (Peter Dimov)
2. **N4166** - Removing auto_ptr
3. **P0414R2** - shared_ptr<T[]>
4. **P0718R2** - Atomic smart pointers

### 고급 주제
1. Hazard Pointers (Maged Michael, 2004)
2. RCU (Read-Copy-Update) in Linux Kernel
3. Epoch-Based Reclamation
4. QSBR (Quiescent State Based Reclamation)

### 실습 과제
1. **Level 1**: 기본 unique_ptr 구현
2. **Level 2**: Reference counting shared_ptr 구현
3. **Level 3**: weak_ptr와 enable_shared_from_this 구현
4. **Level 4**: Lock-free reference counting 구현
5. **Level 5**: Custom allocator 통합

### 디버깅 도구
- **Valgrind**: 메모리 누수 탐지
- **AddressSanitizer**: Use-after-free 탐지
- **ThreadSanitizer**: Data race 탐지
- **LeakSanitizer**: 메모리 누수 탐지

---

## 마무리

스마트 포인터는 단순한 "자동 delete" 이상의 의미를 가집니다:

1. **메모리 안전성**: 메모리 누수와 댕글링 포인터 방지
2. **소유권 의미론**: 코드의 의도를 명확하게 표현
3. **예외 안전성**: RAII를 통한 자동 자원 관리
4. **성능**: 올바르게 사용하면 raw pointer와 동등한 성능
5. **타입 안전성**: 컴파일 타임에 오류 감지

Modern C++에서는 **"raw pointer는 소유권을 의미하지 않는다"**는 원칙을 따르며, 소유권이 있는 경우 반드시 스마트 포인터를 사용해야 합니다.

