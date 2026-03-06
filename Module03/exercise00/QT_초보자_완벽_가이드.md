# Qt 초보자를 위한 완벽 가이드 🚀

이 문서는 Qt가 처음인 당신을 위해 **진짜 기초부터 차근차근** 설명합니다.

---

## 📚 목차
1. [Qt가 뭔데?](#1-qt가-뭔데)
2. [기존 C++와 Qt C++의 차이](#2-기존-c와-qt-c의-차이)
3. [프로젝트 구조 완벽 이해](#3-프로젝트-구조-완벽-이해)
4. [헤더 파일 확장자: .h vs .hpp](#4-헤더-파일-확장자-h-vs-hpp)
5. [CMakeLists.txt vs Makefile](#5-cmakeliststxt-vs-makefile)
6. [사용한 Qt 라이브러리 완벽 분석](#6-사용한-qt-라이브러리-완벽-분석)
7. [코드 한 줄씩 뜯어보기](#7-코드-한-줄씩-뜯어보기)
8. [빌드 과정 이해하기](#8-빌드-과정-이해하기)

---

## 1. Qt가 뭔데?

### 🤔 간단하게 말하면
**Qt = GUI(그래픽 사용자 인터페이스) 프로그램을 쉽게 만들게 해주는 C++ 라이브러리**

### 더 자세히 말하면
- 원래 C++로 윈도우 창, 버튼, 텍스트 입력창 만들려면 **개복잡함**
- Windows면 Win32 API, Mac이면 Cocoa, Linux면 GTK... 각각 다 배워야 함
- Qt는 이걸 **하나의 코드로 통일**해줌
- **크로스 플랫폼**: 같은 코드를 Windows, Mac, Linux에서 다 돌릴 수 있음

### 왜 Qt를 쓰나?
- 버튼 하나 만드는데 100줄 쓸 필요 없음 → 10줄로 끝
- 예쁜 UI 쉽게 만들 수 있음
- 자동차, 의료기기, 산업용 소프트웨어에서 많이 씀 (안정적이라서)

---

## 2. 기존 C++와 Qt C++의 차이

### 일반 C++ 코드
```cpp
#include <iostream>
#include <vector>
#include <string>

int main() {
    std::vector<std::string> names;
    names.push_back("John");
    std::cout << names[0] << std::endl;
    return 0;
}
```
- 표준 라이브러리만 사용 (`std::vector`, `std::string`)
- 콘솔에 텍스트만 출력

### Qt C++ 코드
```cpp
#include <QApplication>
#include <QPushButton>

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    QPushButton button("Click me!");
    button.show();
    return app.exec();
}
```
- Qt 라이브러리 사용 (`QApplication`, `QPushButton`)
- **실제 윈도우 창에 버튼이 나타남**
- 버튼 클릭하면 이벤트 처리 가능

### 핵심 차이점

| 항목 | 일반 C++ | Qt C++ |
|------|----------|--------|
| **문자열** | `std::string` | `QString` (유니코드 지원!) |
| **배열/리스트** | `std::vector` | `QVector` (Qt5), `QList` (Qt6) |
| **입출력** | `std::cout` | `qDebug()` |
| **이벤트 처리** | 직접 구현 (개힘듦) | **시그널/슬롯** 메커니즘 (개쉬움) |
| **GUI** | 없음 | 버튼, 입력창, 테이블 등 기본 제공 |

### 🔥 Qt만의 특별한 기능: 시그널/슬롯

#### 일반 C++ 방식 (콜백 지옥)
```cpp
button.setClickCallback(myFunction);  // 복잡하고 불편
```

#### Qt 방식 (시그널/슬롯)
```cpp
connect(button, &QPushButton::clicked, this, &MyClass::onButtonClicked);
```
- `clicked`는 **시그널** (이벤트 발생)
- `onButtonClicked`는 **슬롯** (이벤트 처리 함수)
- **자동으로 연결**되어 버튼 클릭하면 함수 실행됨

---

## 3. 프로젝트 구조 완벽 이해

```
Module03/exercise00/
├── CMakeLists.txt          # 빌드 설정 파일 (Makefile보다 똑똑함)
├── main.cpp                # 프로그램 시작점
├── MainWindow.h            # 메인 윈도우 클래스 선언
├── MainWindow.cpp          # 메인 윈도우 구현
├── Contact.h               # 연락처 데이터 클래스 선언
├── Contact.cpp             # 연락처 데이터 구현
├── ContactList.h           # 연락처 목록 관리 클래스 선언
├── ContactList.cpp         # 연락처 목록 관리 구현
├── .qtcreator/             # Qt Creator IDE 설정 (무시해도 됨)
│   └── CMakeLists.txt.user
└── build/                  # 빌드 결과물 (실행파일, 중간 파일들)
    ├── CMakeFiles/
    ├── Qt_6_8_3_for_macOS-Debug/
    └── phonebook           # 실행파일!
```

### 각 폴더/파일이 뭐하는 애들인지

#### 📁 `build/` 폴더
- **컴파일 결과물**이 저장되는 곳
- 소스코드를 기계어로 변환한 파일들
- `.o` 파일: 오브젝트 파일 (중간 단계)
- `phonebook`: 최종 실행파일
- **절대 손대지 마세요!** 삭제해도 다시 빌드하면 생김

**왜 이런 폴더가 필요한가?**
- 소스코드와 실행파일을 분리해서 관리
- 빌드할 때마다 소스코드 폴더가 더러워지는 걸 방지
- Git에 올릴 때 build 폴더는 제외 (`.gitignore`에 추가)

#### 📁 `.qtcreator/` 폴더
- **Qt Creator IDE**가 만든 설정 파일
- IDE에서 프로젝트 열었을 때의 상태 저장
  - 어떤 파일을 열었는지
  - 창 크기는 어땠는지
  - 빌드 설정은 뭐였는지
- **다른 사람과 공유 안 해도 됨** (개인 설정이라서)
- 삭제해도 Qt Creator가 다시 만듦

**CMakeLists.txt.user가 뭔데?**
- 사용자별 빌드 설정
- 예: 너는 Qt를 `/usr/local/Qt/`에 설치했고, 나는 `~/Qt/`에 설치했음
- 이런 **개인적인 경로 정보** 저장

---

## 4. 헤더 파일 확장자: .h vs .hpp

### 왜 `.h`를 썼는가?

#### 역사적 배경
- `.h`: C언어부터 쓰던 전통적인 확장자
- `.hpp`: C++만의 헤더라는 걸 명시하기 위해 나중에 생김

#### Qt의 공식 스타일
```cpp
// Qt 공식 헤더들
#include <QString>      // .h도 .hpp도 없음!
#include <QVector>
#include <QMainWindow>
```
- Qt는 **확장자를 아예 안 씀**
- Qt 프로젝트에서는 `.h`를 쓰는 게 관례

#### 실전에서의 선택

| 확장자 | 언제 쓰나 | 장점 |
|--------|----------|------|
| `.h` | C/C++ 혼용, Qt 프로젝트 | 짧고 간결, Qt 스타일과 일치 |
| `.hpp` | 순수 C++ 프로젝트 | C++ 헤더임을 명확히 표시 |

**이 프로젝트에서 `.h`를 쓴 이유**
1. Qt 프레임워크 스타일 따름
2. Qt Creator가 기본으로 `.h` 생성
3. 대부분의 Qt 프로젝트가 `.h` 사용
4. 짧아서 편함

### 실제 차이는?
**없습니다!** 컴파일러는 신경 안 씀. 그냥 관례의 차이.

```cpp
// 둘 다 똑같이 동작함
#include "Contact.h"
#include "Contact.hpp"
```

---

## 5. CMakeLists.txt vs Makefile

### 🤷 빌드 도구가 왜 필요한가?

#### 수동으로 컴파일한다면?
```bash
g++ -c main.cpp -o main.o
g++ -c Contact.cpp -o Contact.o
g++ -c ContactList.cpp -o ContactList.o
g++ -c MainWindow.cpp -o MainWindow.o
g++ main.o Contact.o ContactList.o MainWindow.o -o phonebook -lQt6Widgets
```
- 파일 100개면? **100번 타이핑**
- 하나만 수정해도 전체 다시 컴파일? **비효율**
- Qt 라이브러리 경로는? **개복잡**

#### → 자동화 도구 필요!

### Makefile (전통적 방식)

```makefile
CXX = g++
CXXFLAGS = -I/usr/local/Qt/include
LDFLAGS = -L/usr/local/Qt/lib -lQt6Widgets

phonebook: main.o Contact.o
	$(CXX) main.o Contact.o -o phonebook $(LDFLAGS)

main.o: main.cpp
	$(CXX) $(CXXFLAGS) -c main.cpp

Contact.o: Contact.cpp
	$(CXX) $(CXXFLAGS) -c Contact.cpp
```

**Makefile의 문제점**
1. **경로가 하드코딩됨** → 다른 컴퓨터에서 안 돌아감
2. **복잡한 의존성 관리** → 손으로 다 써야 함
3. **크로스 플랫폼 어려움** → Windows/Mac/Linux 따로 작성
4. **Qt 설정 찾기 귀찮음** → Qt 어디 설치됐는지 수동으로 찾아야 함

### CMakeLists.txt (현대적 방식)

```cmake
cmake_minimum_required(VERSION 3.16)
project(PhonebookQt LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)

find_package(Qt6 REQUIRED COMPONENTS Widgets)  # 자동으로 Qt 찾음!

add_executable(phonebook
    main.cpp
    MainWindow.cpp
    Contact.cpp
    ContactList.cpp
)

target_link_libraries(phonebook PRIVATE Qt6::Widgets)
```

**CMake의 장점**
1. **자동으로 Qt 위치 찾음** (`find_package`)
2. **크로스 플랫폼** → Windows/Mac/Linux 모두 같은 파일 사용
3. **의존성 자동 관리** → 어떤 파일이 어떤 파일에 의존하는지 자동 파악
4. **IDE 통합** → Qt Creator, Visual Studio, Xcode 모두 지원

### 빌드 과정 비교

#### Makefile 방식
```bash
make                # 직접 컴파일
```

#### CMake 방식
```bash
mkdir build         # 1. 빌드 디렉토리 생성
cd build
cmake ..            # 2. CMake가 Makefile 생성
make                # 3. make로 컴파일
```

**CMake는 Makefile을 만드는 도구!**
- CMake = "Makefile 생성기"
- Windows에서는 Visual Studio 프로젝트 파일 생성
- Mac에서는 Xcode 프로젝트 파일 생성

---

## 6. 사용한 Qt 라이브러리 완벽 분석

### 📦 Qt는 모듈 시스템

Qt는 거대한 라이브러리를 **모듈**로 나눠놨음:
- **QtCore**: 기본 기능 (문자열, 파일, 자료구조)
- **QtWidgets**: GUI 위젯들 (버튼, 입력창, 테이블)
- **QtNetwork**: 네트워크 통신
- **QtSql**: 데이터베이스
- **QtMultimedia**: 오디오/비디오
- 등등 30개 이상...

**이 프로젝트는 QtWidgets만 사용**
```cmake
find_package(Qt6 REQUIRED COMPONENTS Widgets)
```

---

### 🔍 코드에서 사용한 Qt 클래스 분석

#### 1. **기본 자료구조** (QtCore 모듈)

##### `QString` - Qt의 문자열
```cpp
#include <QString>

QString name = "홍길동";  // 유니코드 자동 지원!
```

**왜 `std::string` 안 쓰나?**
- `std::string`: ASCII 위주, 한글 처리 귀찮음
- `QString`: 유니코드 완벽 지원, 한글/중국어/이모지 다 됨
- Qt 함수들이 전부 `QString` 기반

**주요 기능**
```cpp
QString text = "  Hello  ";
text.trimmed();              // 공백 제거
text.isEmpty();              // 비어있는지 확인
text.contains("Hello");      // 포함 여부
```

##### `QVector` - Qt의 동적 배열
```cpp
#include <QVector>

QVector<Contact> contacts;
contacts.append(contact);    // 추가
contacts.size();             // 크기
contacts[0];                 // 접근
```

**왜 `std::vector` 안 쓰나?**
- Qt5까지는 `QVector`가 더 최적화됨
- Qt6부터는 `QList` 권장 (더 빠름)
- 하지만 호환성 위해 `QVector`도 여전히 사용

#### 2. **GUI 위젯들** (QtWidgets 모듈)

##### `QApplication` - 애플리케이션 실행 엔진
```cpp
#include <QApplication>

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);  // GUI 애플리케이션 시작
    // ... 윈도우 생성 ...
    return app.exec();  // 이벤트 루프 시작
}
```

**뭐하는 애?**
- **이벤트 루프 실행**: 마우스 클릭, 키보드 입력 등 감지
- **운영체제와 통신**: Windows/Mac/Linux API 연결
- **테마 적용**: 시스템 UI 스타일 자동 적용

**`app.exec()`가 없으면?**
→ 창이 1초 띄웠다가 바로 꺼짐 (이벤트 처리 안 됨)

##### `QMainWindow` - 메인 윈도우
```cpp
#include <QMainWindow>

class MainWindow : public QMainWindow {
    Q_OBJECT  // Qt 매크로 (필수!)
public:
    MainWindow(QWidget *parent = nullptr);
};
```

**왜 상속받나?**
- Qt의 위젯은 **상속**으로 커스터마이징
- `QMainWindow` = 메뉴바, 툴바, 상태바 기본 제공

**`Q_OBJECT` 매크로는 뭔데?**
- Qt의 **시그널/슬롯** 시스템 사용하려면 필수
- **메타 정보** 자동 생성 (런타임 타입 정보)
- 이거 없으면 `connect()` 안 먹힘

##### `QLineEdit` - 텍스트 입력창
```cpp
#include <QLineEdit>

QLineEdit *nameEdit = new QLineEdit(this);
nameEdit->setPlaceholderText("이름을 입력하세요");
QString text = nameEdit->text();  // 입력된 텍스트 가져오기
```

**HTML의 `<input type="text">`와 같은 역할**

##### `QPushButton` - 버튼
```cpp
#include <QPushButton>

QPushButton *button = new QPushButton("클릭", this);
connect(button, &QPushButton::clicked, this, &MyClass::onClicked);
```

**클릭 이벤트 처리**
- `clicked` 시그널 발생
- `onClicked` 슬롯 함수 실행

##### `QTableWidget` - 테이블 (엑셀 같은거)
```cpp
#include <QTableWidget>

QTableWidget *table = new QTableWidget(this);
table->setColumnCount(3);  // 열 3개
table->setHorizontalHeaderLabels({"이름", "전화번호", "이메일"});
table->setItem(0, 0, new QTableWidgetItem("홍길동"));
```

**스프레드시트처럼 데이터 표시**

#### 3. **레이아웃** (자동 배치)

##### `QVBoxLayout` - 세로 배치
```cpp
#include <QVBoxLayout>

QVBoxLayout *layout = new QVBoxLayout();
layout->addWidget(button1);
layout->addWidget(button2);  // 버튼이 세로로 쌓임
```

##### `QHBoxLayout` - 가로 배치
```cpp
#include <QHBoxLayout>

QHBoxLayout *layout = new QHBoxLayout();
layout->addWidget(button1);
layout->addWidget(button2);  // 버튼이 가로로 나열
```

##### `QFormLayout` - 폼 레이아웃
```cpp
#include <QFormLayout>

QFormLayout *layout = new QFormLayout();
layout->addRow("이름:", nameEdit);
layout->addRow("전화:", phoneEdit);
```

**HTML의 `<form>` 같은 역할**

**왜 레이아웃을 쓰나?**
- 수동으로 위치 지정: `button->move(10, 20)` → 창 크기 바꾸면 깨짐
- 레이아웃 사용: 자동으로 크기 조정, 반응형

#### 4. **다이얼로그**

##### `QFileDialog` - 파일 선택 창
```cpp
#include <QFileDialog>

QString filePath = QFileDialog::getSaveFileName(
    this, "저장", "", "JSON Files (*.json)"
);
```

**운영체제의 표준 파일 선택 창 띄움**

##### `QMessageBox` - 알림창
```cpp
#include <QMessageBox>

QMessageBox::information(this, "성공", "저장 완료!");
QMessageBox::warning(this, "오류", "파일을 열 수 없습니다.");
```

**JavaScript의 `alert()` 같은 역할**

#### 5. **데이터 처리**

##### `QJsonObject` / `QJsonArray` - JSON 처리
```cpp
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonDocument>

QJsonObject obj;
obj["name"] = "홍길동";
obj["age"] = 30;

QJsonDocument doc(obj);
QString jsonString = doc.toJson();  // JSON 문자열로 변환
```

**왜 JSON?**
- 데이터 저장 형식으로 JSON 사용
- 다른 프로그램과 데이터 공유 쉬움

##### `QFile` - 파일 입출력
```cpp
#include <QFile>

QFile file("data.json");
if (file.open(QIODevice::WriteOnly)) {
    file.write(data);
    file.close();
}
```

**`std::fstream`과 같은 역할**

---

## 7. 코드 한 줄씩 뜯어보기

### 📄 `main.cpp` - 프로그램 시작점

```cpp
#include <QApplication>  // GUI 앱 실행 엔진
#include "MainWindow.h"  // 우리가 만든 윈도우 클래스

int main(int argc, char *argv[]) {
    // 1. Qt 애플리케이션 객체 생성
    //    - argc, argv: 명령줄 인자 (터미널에서 실행할 때)
    QApplication app(argc, argv);
    
    // 2. 메인 윈도우 생성
    MainWindow window;
    
    // 3. 윈도우 크기 설정 (720x480 픽셀)
    window.resize(720, 480);
    
    // 4. 윈도우 화면에 표시
    window.show();
    
    // 5. 이벤트 루프 시작 (프로그램이 여기서 대기)
    //    - 마우스 클릭, 키보드 입력 등 이벤트 처리
    //    - 창 닫기 전까지 계속 실행
    return app.exec();
}
```

**이벤트 루프가 뭔데?**
```
무한 반복:
    이벤트 발생했나? (마우스 클릭, 키 입력 등)
    → Yes: 해당 이벤트 처리 함수 호출
    → No: 대기
    
    창 닫기 버튼 눌렀나?
    → Yes: 루프 종료, 프로그램 종료
```

---

### 📄 `Contact.h` - 연락처 데이터 클래스

```cpp
#ifndef CONTACT_H  // 헤더 가드 (중복 포함 방지)
#define CONTACT_H

#include <QString>      // Qt 문자열
#include <QJsonObject>  // JSON 변환용

class Contact {
public:
    Contact() = default;  // 기본 생성자 (빈 연락처)
    
    // 생성자: 이름, 전화번호, 이메일 받아서 초기화
    Contact(QString name, QString phone, QString email);

    // Getter 함수들 (데이터 읽기)
    const QString &name() const;   // const 참조 반환 (복사 안 함, 빠름)
    const QString &phone() const;
    const QString &email() const;

    // Setter 함수들 (데이터 수정)
    void setName(const QString &name);
    void setPhone(const QString &phone);
    void setEmail(const QString &email);

    // JSON 변환 함수들
    QJsonObject toJson() const;              // Contact → JSON
    static Contact fromJson(const QJsonObject &obj);  // JSON → Contact

private:
    // 멤버 변수 (Qt 관례: m_ 접두사)
    QString m_name;
    QString m_phone;
    QString m_email;
};

#endif
```

**왜 Getter/Setter를 쓰나?**
```cpp
// 직접 접근 (나쁨)
contact.m_name = "홍길동";  // private이라 안 됨

// Getter/Setter 사용 (좋음)
contact.setName("홍길동");  // 나중에 유효성 검사 추가 가능
QString name = contact.name();
```

---

### 📄 `Contact.cpp` - 구현

```cpp
#include "Contact.h"

// 생성자: 초기화 리스트 사용
Contact::Contact(QString name, QString phone, QString email)
    : m_name(std::move(name)),    // std::move: 복사 대신 이동 (성능 향상)
      m_phone(std::move(phone)),
      m_email(std::move(email)) {}

// Getter 함수들: 참조 반환으로 복사 방지
const QString &Contact::name() const {
    return m_name;
}

const QString &Contact::phone() const {
    return m_phone;
}

const QString &Contact::email() const {
    return m_email;
}

// Setter 함수들
void Contact::setName(const QString &name) {
    m_name = name;
}

void Contact::setPhone(const QString &phone) {
    m_phone = phone;
}

void Contact::setEmail(const QString &email) {
    m_email = email;
}

// JSON 변환: 저장할 때 사용
QJsonObject Contact::toJson() const {
    QJsonObject obj;
    obj["name"] = m_name;
    obj["phone"] = m_phone;
    obj["email"] = m_email;
    return obj;
    // 결과: {"name": "홍길동", "phone": "010-1234-5678", "email": "hong@example.com"}
}

// JSON에서 Contact 생성: 불러올 때 사용
Contact Contact::fromJson(const QJsonObject &obj) {
    return Contact(
        obj.value("name").toString(),   // JSON에서 "name" 필드 읽기
        obj.value("phone").toString(),
        obj.value("email").toString()
    );
}
```

---

### 📄 `MainWindow.h` - 메인 윈도우 클래스

```cpp
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>  // 메인 윈도우 클래스
#include <QLineEdit>    // 텍스트 입력창
#include <QPushButton>  // 버튼
#include <QTableWidget> // 테이블
#include <QVector>      // 동적 배열

#include "ContactList.h"  // 연락처 목록 관리

// QMainWindow 상속: 기본 윈도우 기능 사용
class MainWindow : public QMainWindow {
    Q_OBJECT  // Qt 메타 오브젝트 시스템 (시그널/슬롯 필수)

public:
    // 생성자: parent는 부모 위젯 (보통 nullptr)
    explicit MainWindow(QWidget *parent = nullptr);

private slots:  // 슬롯 함수들 (이벤트 처리)
    void onAddClicked();       // "추가" 버튼 클릭
    void onUpdateClicked();    // "수정" 버튼 클릭
    void onDeleteClicked();    // "삭제" 버튼 클릭
    void onSearchChanged(const QString &text);  // 검색어 변경
    void onClearSearch();      // 검색 초기화
    void onSaveClicked();      // 저장 버튼
    void onLoadClicked();      // 불러오기 버튼
    void onSelectionChanged(); // 테이블 선택 변경

private:
    // UI 구성 함수들
    void buildUi();            // 위젯 생성 및 배치
    void refreshTable();       // 테이블 갱신
    
    // 폼 관련 함수들
    Contact readForm() const;  // 입력 필드에서 Contact 생성
    bool validateForm(QString *errorMessage) const;  // 입력 검증
    
    // 메시지 표시
    void showInfo(const QString &title, const QString &message);
    void showError(const QString &title, const QString &message);

    // 데이터
    ContactList m_contacts;     // 전체 연락처 목록
    QVector<int> m_viewIndices; // 현재 표시 중인 인덱스 (검색 결과)

    // UI 위젯들 (포인터로 관리)
    QLineEdit *m_nameEdit = nullptr;
    QLineEdit *m_phoneEdit = nullptr;
    QLineEdit *m_emailEdit = nullptr;
    QLineEdit *m_searchEdit = nullptr;

    QPushButton *m_addButton = nullptr;
    QPushButton *m_updateButton = nullptr;
    QPushButton *m_deleteButton = nullptr;
    QPushButton *m_clearSearchButton = nullptr;
    QPushButton *m_saveButton = nullptr;
    QPushButton *m_loadButton = nullptr;

    QTableWidget *m_table = nullptr;
};

#endif
```

**왜 포인터를 쓰나?**
```cpp
// 스택 할당 (나쁨)
QLineEdit nameEdit;  // 객체가 너무 큼, 복사 비용 큼

// 힙 할당 (좋음)
QLineEdit *nameEdit = new QLineEdit(this);  // 포인터만 저장
```

**`= nullptr` 초기화는 왜?**
- 초기화 안 하면 쓰레기 값 (위험)
- `nullptr`로 초기화해서 "아직 생성 안 됨" 표시

---

### 📄 `MainWindow.cpp` - 핵심 로직

#### 생성자
```cpp
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent) {  // 부모 클래스 생성자 호출
    buildUi();       // UI 구성
    refreshTable();  // 테이블 초기화
}
```

#### UI 구성
```cpp
void MainWindow::buildUi() {
    // 1. 중앙 위젯 생성 (QMainWindow는 중앙 위젯 필요)
    QWidget *central = new QWidget(this);
    setCentralWidget(central);
    setWindowTitle("Graphical Phonebook");

    // 2. 입력 필드들 생성
    m_nameEdit = new QLineEdit(this);
    m_phoneEdit = new QLineEdit(this);
    m_emailEdit = new QLineEdit(this);
    m_searchEdit = new QLineEdit(this);
    m_searchEdit->setPlaceholderText("Search by name, phone, or email");

    // 3. 버튼들 생성
    m_addButton = new QPushButton("Add", this);
    m_updateButton = new QPushButton("Update", this);
    m_deleteButton = new QPushButton("Delete", this);
    // ... 나머지 버튼들 ...

    // 4. 테이블 생성 및 설정
    m_table = new QTableWidget(this);
    m_table->setColumnCount(3);  // 열 3개
    m_table->setHorizontalHeaderLabels({"Name", "Phone", "Email"});
    m_table->horizontalHeader()->setStretchLastSection(true);  // 마지막 열 늘리기
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);  // 행 단위 선택
    m_table->setSelectionMode(QAbstractItemView::SingleSelection);  // 한 행만 선택
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);    // 직접 수정 불가

    // 5. 폼 레이아웃 (라벨:입력창)
    QFormLayout *formLayout = new QFormLayout();
    formLayout->addRow("Name", m_nameEdit);
    formLayout->addRow("Phone", m_phoneEdit);
    formLayout->addRow("Email", m_emailEdit);

    // 6. 버튼 행 (가로 배치)
    QHBoxLayout *buttonRow = new QHBoxLayout();
    buttonRow->addWidget(m_addButton);
    buttonRow->addWidget(m_updateButton);
    buttonRow->addWidget(m_deleteButton);
    buttonRow->addStretch();  // 빈 공간 (버튼들 왼쪽 정렬)
    buttonRow->addWidget(m_saveButton);
    buttonRow->addWidget(m_loadButton);

    // 7. 검색 행
    QHBoxLayout *searchRow = new QHBoxLayout();
    searchRow->addWidget(m_searchEdit);
    searchRow->addWidget(m_clearSearchButton);

    // 8. 메인 레이아웃 (세로 배치)
    QVBoxLayout *mainLayout = new QVBoxLayout(central);
    mainLayout->addLayout(formLayout);   // 폼
    mainLayout->addLayout(buttonRow);    // 버튼들
    mainLayout->addLayout(searchRow);    // 검색
    mainLayout->addWidget(m_table);      // 테이블

    // 9. 시그널/슬롯 연결 (이벤트 바인딩)
    connect(m_addButton, &QPushButton::clicked, this, &MainWindow::onAddClicked);
    connect(m_updateButton, &QPushButton::clicked, this, &MainWindow::onUpdateClicked);
    connect(m_deleteButton, &QPushButton::clicked, this, &MainWindow::onDeleteClicked);
    connect(m_searchEdit, &QLineEdit::textChanged, this, &MainWindow::onSearchChanged);
    connect(m_clearSearchButton, &QPushButton::clicked, this, &MainWindow::onClearSearch);
    connect(m_saveButton, &QPushButton::clicked, this, &MainWindow::onSaveClicked);
    connect(m_loadButton, &QPushButton::clicked, this, &MainWindow::onLoadClicked);
    connect(m_table, &QTableWidget::itemSelectionChanged, this, &MainWindow::onSelectionChanged);
}
```

**`connect()` 함수 이해하기**
```cpp
connect(보내는객체, &클래스::시그널, 받는객체, &클래스::슬롯);

// 예시
connect(m_addButton, &QPushButton::clicked, this, &MainWindow::onAddClicked);
//      버튼이        클릭되면              이 윈도우의 onAddClicked 함수 호출
```

#### 연락처 추가
```cpp
void MainWindow::onAddClicked() {
    // 1. 입력 검증
    QString error;
    if (!validateForm(&error)) {
        showError("Validation", error);
        return;
    }

    // 2. 폼에서 Contact 생성
    Contact contact = readForm();
    
    // 3. 중복 체크 및 추가
    if (!m_contacts.add(contact)) {
        showError("Duplicate", "This contact already exists.");
        return;
    }
    
    // 4. 입력 필드 초기화
    m_nameEdit->clear();
    m_phoneEdit->clear();
    m_emailEdit->clear();
    
    // 5. 테이블 갱신
    refreshTable();
}
```

#### 테이블 갱신
```cpp
void MainWindow::refreshTable() {
    // 1. 검색 수행 (검색어가 비어있으면 전체 표시)
    m_viewIndices = m_contacts.search(m_searchEdit->text());
    const QVector<Contact> &contacts = m_contacts.all();

    // 2. 테이블 행 개수 설정
    m_table->setRowCount(m_viewIndices.size());
    
    // 3. 각 행에 데이터 채우기
    for (int row = 0; row < m_viewIndices.size(); ++row) {
        const Contact &c = contacts[m_viewIndices[row]];
        m_table->setItem(row, 0, new QTableWidgetItem(c.name()));
        m_table->setItem(row, 1, new QTableWidgetItem(c.phone()));
        m_table->setItem(row, 2, new QTableWidgetItem(c.email()));
    }
    
    // 4. 열 너비 자동 조정
    m_table->resizeColumnsToContents();
}
```

#### 파일 저장
```cpp
void MainWindow::onSaveClicked() {
    // 1. 파일 저장 대화상자
    const QString filePath = QFileDialog::getSaveFileName(
        this,                       // 부모 위젯
        "Save Contacts",            // 제목
        QString(),                  // 기본 경로 (빈 문자열)
        "JSON Files (*.json)"       // 필터
    );
    if (filePath.isEmpty()) {  // 취소 누르면 빈 문자열
        return;
    }

    // 2. 연락처들을 JSON 배열로 변환
    QJsonArray array;
    for (const Contact &c : m_contacts.all()) {
        array.append(c.toJson());
    }

    // 3. JSON 문서 생성
    QJsonDocument doc(array);
    
    // 4. 파일 쓰기
    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly)) {
        showError("Save", "Failed to open file for writing.");
        return;
    }
    file.write(doc.toJson());  // JSON을 문자열로 변환해서 쓰기
    file.close();
    
    showInfo("Save", "Contacts saved successfully.");
}
```

---

## 8. 빌드 과정 이해하기

### 전체 흐름

```
소스코드 (.cpp, .h)
    ↓
CMake가 빌드 시스템 생성
    ↓
MOC (Meta Object Compiler) - Qt 전용 전처리
    ↓
C++ 컴파일러 (g++, clang++)
    ↓
링커 (Linker)
    ↓
실행파일 (phonebook)
```

### 단계별 설명

#### 1. CMake 실행
```bash
cd build
cmake ..
```

**CMake가 하는 일:**
- `CMakeLists.txt` 읽기
- Qt6 설치 위치 찾기 (`find_package`)
- Makefile 생성

#### 2. MOC (Meta Object Compiler)
```bash
# Qt가 자동으로 실행
moc MainWindow.h -o moc_MainWindow.cpp
```

**MOC가 하는 일:**
- `Q_OBJECT` 매크로 처리
- 시그널/슬롯 코드 자동 생성
- 메타 정보 생성

**왜 필요한가?**
- C++는 기본적으로 런타임 타입 정보 제한적
- Qt는 `connect()`에서 문자열로 시그널/슬롯 찾아야 함
- MOC가 이런 메타 정보를 생성해줌

#### 3. 컴파일
```bash
g++ -c MainWindow.cpp -o MainWindow.o
g++ -c Contact.cpp -o Contact.o
# ...
```

**각 .cpp 파일을 오브젝트 파일(.o)로 변환**

#### 4. 링킹
```bash
g++ main.o MainWindow.o Contact.o ContactList.o moc_MainWindow.o \
    -o phonebook \
    -lQt6Widgets -lQt6Core -lQt6Gui
```

**모든 오브젝트 파일과 Qt 라이브러리를 합쳐서 실행파일 생성**

#### 5. 실행
```bash
./phonebook
```

---

### CMakeLists.txt 완벽 분석

```cmake
# CMake 최소 버전 (너무 낮으면 에러)
cmake_minimum_required(VERSION 3.16)

# 프로젝트 이름 및 언어 설정
project(PhonebookQt LANGUAGES CXX)

# C++ 표준 버전 (C++17 사용)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)  # 필수로 지정

# macOS OpenGL 문제 해결 (Qt6 버그 우회)
if(APPLE)
    # WrapOpenGL 더미 타겟 생성 (Qt6가 찾기 전에)
    if(NOT TARGET WrapOpenGL::WrapOpenGL)
        add_library(WrapOpenGL::WrapOpenGL INTERFACE IMPORTED)
        set_target_properties(WrapOpenGL::WrapOpenGL PROPERTIES
            INTERFACE_LINK_LIBRARIES ""
        )
    endif()
    
    # OpenGL 검색 비활성화
    set(CMAKE_DISABLE_FIND_PACKAGE_OpenGL TRUE)
endif()

# Qt6 찾기 (Widgets 모듈 필요)
find_package(Qt6 REQUIRED COMPONENTS Widgets)

# Qt 표준 설정 (MOC, UIC 자동 실행)
qt_standard_project_setup()

# 실행파일 생성
add_executable(phonebook
  main.cpp
  MainWindow.cpp
  Contact.cpp
  ContactList.cpp
)

# Qt 라이브러리 링크
target_link_libraries(phonebook PRIVATE Qt6::Widgets)

# 헤더 파일 경로 추가
target_include_directories(phonebook PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
```

**핵심 명령어 설명**

| 명령어 | 설명 |
|--------|------|
| `find_package` | 외부 라이브러리(Qt6) 찾기 |
| `add_executable` | 실행파일 생성할 소스 지정 |
| `target_link_libraries` | 라이브러리 링크 (Qt6::Widgets) |
| `qt_standard_project_setup` | Qt MOC, UIC 자동 실행 설정 |

---

## 🎯 정리: 핵심 개념 요약

### Qt vs 일반 C++

| 항목 | 일반 C++ | Qt C++ |
|------|----------|--------|
| 문자열 | `std::string` | `QString` (유니코드) |
| 배열 | `std::vector` | `QVector`, `QList` |
| GUI | 없음 | `QWidget`, `QPushButton` 등 |
| 이벤트 | 콜백 함수 | **시그널/슬롯** |

### 디렉토리 역할

- **`build/`**: 컴파일 결과물 (실행파일)
- **`.qtcreator/`**: Qt Creator IDE 설정 (개인용)

### 헤더 확장자

- **`.h`**: 전통적, Qt 스타일
- **`.hpp`**: C++ 전용 명시

### CMakeLists.txt vs Makefile

| 특징 | Makefile | CMakeLists.txt |
|------|----------|----------------|
| 크로스 플랫폼 | X | O |
| 의존성 자동 관리 | X | O |
| Qt 자동 찾기 | X | O |
| IDE 통합 | 제한적 | 완벽 |

### Qt 라이브러리 구조

```
Qt6
├── QtCore (기본 기능)
├── QtWidgets (GUI)
├── QtNetwork
├── QtSql
└── ...
```

**이 프로젝트는 QtWidgets만 사용**

### 빌드 과정

```
1. CMake 실행 → Makefile 생성
2. MOC 실행 → Q_OBJECT 처리
3. 컴파일 → .o 파일 생성
4. 링킹 → 실행파일 생성
```

---

## 💡 초보자 팁

### 1. Qt 공식 문서 활용
- https://doc.qt.io/qt-6/
- 예: `QString` 검색하면 모든 함수 설명 나옴

### 2. Qt Creator 사용하기
- 코드 자동완성
- UI 디자이너 (드래그 앤 드롭)
- 디버거 내장

### 3. 시그널/슬롯 디버깅
```cpp
// 연결 확인
bool ok = connect(button, &QPushButton::clicked, this, &MyClass::onClicked);
if (!ok) {
    qDebug() << "연결 실패!";
}
```

### 4. 자주 하는 실수

#### 실수 1: `Q_OBJECT` 빼먹기
```cpp
class MyWidget : public QWidget {
    // Q_OBJECT 없음 → connect() 안 됨!
};
```

#### 실수 2: 부모 위젯 안 넘기기
```cpp
QPushButton *button = new QPushButton();  // 나쁨: 메모리 누수
QPushButton *button = new QPushButton(this);  // 좋음: 자동 삭제
```

**Qt는 부모 위젯이 삭제되면 자식 위젯도 자동 삭제**

#### 실수 3: `app.exec()` 빼먹기
```cpp
int main() {
    QApplication app(argc, argv);
    MainWindow window;
    window.show();
    // return app.exec(); 없음 → 창이 바로 꺼짐!
}
```

---

## 🚀 다음 단계

### 배울 것들
1. **Qt Designer**: UI를 코드 대신 드래그 앤 드롭으로 만들기
2. **QML**: 선언형 UI (HTML/CSS 같은 느낌)
3. **Model/View 패턴**: 대량 데이터 효율적 표시
4. **Qt Network**: 웹 통신
5. **Qt Multimedia**: 오디오/비디오

### 추천 연습 프로젝트
- 계산기
- 메모장
- 채팅 프로그램
- 이미지 뷰어

---

## 📞 용어 사전

| 용어 | 설명 |
|------|------|
| **위젯 (Widget)** | GUI 구성 요소 (버튼, 입력창 등) |
| **시그널 (Signal)** | 이벤트 발생 알림 (버튼 클릭) |
| **슬롯 (Slot)** | 이벤트 처리 함수 |
| **레이아웃 (Layout)** | 위젯 자동 배치 시스템 |
| **MOC** | Qt 메타 오브젝트 컴파일러 |
| **Q_OBJECT** | Qt 메타 시스템 사용 매크로 |
| **QApplication** | GUI 앱 실행 엔진 |
| **이벤트 루프** | 사용자 입력 대기 및 처리 루프 |

---

이제 Qt가 뭔지, 왜 쓰는지, 어떻게 동작하는지 완벽하게 이해했을 겁니다! 🎉

질문 있으면 언제든 물어보세요!
