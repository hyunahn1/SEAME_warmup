# Qt 멀티스레드 레이싱 게임

Qt 6 기반의 멀티스레드 레이싱 시뮬레이션 프로젝트입니다. 각 자동차를 별도 스레드에서 실행하고, 신호/슬롯으로 안전하게 GUI를 갱신합니다.

## 개요

이 프로젝트는 여러 대의 자동차가 동시에 달리는 레이싱 게임을 구현합니다. 스레드 관리, 동기화, 교차 스레드 통신 패턴을 실전 구조로 구성했습니다.

## 주요 기능

- **멀티스레드 구조**: 각 자동차가 개별 워커 스레드에서 동작
- **동기화**: `QMutex`로 공유 자원 접근 보호
- **신호/슬롯 통신**: 워커 스레드 → 메인 스레드 안전 전송
- **실시간 렌더링**: 60 FPS UI 업데이트
- **레이스 제어**: Start / Pause / Reset
- **일관된 재개 동작**: Pause 후 Start 시 현재 위치에서 이어서 시작
- **랜덤성 강화**: 새 레이스 시작 시 기본 속도 랜덤화
- **안정성 개선**: `QPointer` 기반 안전한 스레드/워커 정리

## 기술 스택

- **Qt 6.8+**
- **C++17**
- **CMake 3.16+**

### 사용 Qt 컴포넌트

- `QThread`, `QMutex`, `QTimer`
- `QObject::moveToThread()`
- `Signals & Slots`
- `QPainter`
- `QPointer`

## 아키텍처

### 스레딩 모델

```
Main Thread (GUI)
├── QTimer (60 FPS)
├── Thread 1 → CarWorker → Car (Red)
├── Thread 2 → CarWorker → Car (Blue)
├── Thread 3 → CarWorker → Car (Green)
├── Thread 4 → CarWorker → Car (Yellow)
└── Thread 5 → CarWorker → Car (Purple)
```

### 신호/슬롯 데이터 흐름

```
CarWorker::run() [Worker Thread]
    ↓
Car::move() [Worker Thread]
    ↓
emit positionChanged(position)
    ↓
Qt Event Queue
    ↓
CarWidget::updatePosition() [Main Thread]
    ↓
GUI Update
```

## 프로젝트 구조

```
Module04/exercise00/
├── CMakeLists.txt
├── main.cpp
├── Car.h / Car.cpp
├── RaceTrack.h / RaceTrack.cpp
├── CarWorker.h / CarWorker.cpp
└── RacingGame.h / RacingGame.cpp
```

## 빌드

### 필요 조건

- Qt 6.8+
- CMake 3.16+
- C++17 컴파일러

### 빌드 방법

```bash
cd Module04/exercise00
mkdir build
cd build
cmake -DCMAKE_PREFIX_PATH=/path/to/Qt/6.x.x/macos ..
make
```

## 사용법

### 컨트롤

- **Start**: 레이스 시작 (리셋 상태면 새 레이스 시작)
- **Pause**: 일시정지
- **Reset**: 모든 자동차를 시작 위치로 복귀

### 동작 규칙

1. Start → 레이스 시작
2. Pause → 현재 위치에서 정지
3. Start → 같은 위치에서 재개
4. Reset → 0 위치로 초기화
5. Reset 이후 Start → 기본 속도 재랜덤

## 구현 포인트

### 스레드 안전성

모든 GUI 업데이트는 메인 스레드에서 처리됩니다.

```cpp
emit positionChanged(position); // worker
void CarWidget::updatePosition(int pos) {
    m_position = pos;
    update();
}
```

### 동기화

```cpp
void CarWorker::run() {
    while (running) {
        m_mutex->lock();
        m_car->move();
        m_mutex->unlock();
        QThread::msleep(50);
    }
}
```

### 안전한 정리

스레드/워커는 `QPointer`로 관리하여 삭제된 객체 접근을 방지합니다.

```cpp
QList<QPointer<QThread>> m_threads;
QList<QPointer<CarWorker>> m_workers;
```

## 성능

- 워커 스레드 5개 + 메인 스레드 1개
- 이동 업데이트: 50ms 간격
- UI 렌더링: 60 FPS

## 제한 사항

- 자동차 수는 고정(5대)
- 충돌/물리 모델은 단순화

## 라이선스

SEA:ME Module04 과제용 (교육 목적)

## 참고

- https://doc.qt.io/qt-6/thread-basics.html
- https://doc.qt.io/qt-6/qthread.html
- https://doc.qt.io/qt-6/signalsandslots.html
- https://doc.qt.io/qt-6/qmutex.html
