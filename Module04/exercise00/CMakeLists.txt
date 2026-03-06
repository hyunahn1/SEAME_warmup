cmake_minimum_required(VERSION 3.16)
project(RacingGame VERSION 1.0.0 LANGUAGES CXX)

# C++17 표준 사용
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# macOS에서 OpenGL 관련 문제 해결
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

# Qt 6 모듈 찾기
find_package(Qt6 REQUIRED COMPONENTS Widgets)

qt_standard_project_setup()

# 실행 파일 정의
add_executable(RacingGame
    main.cpp
    Car.cpp
    Car.h
    RaceTrack.cpp
    RaceTrack.h
    CarWorker.cpp
    CarWorker.h
    RacingGame.cpp
    RacingGame.h
)

# Qt 모듈 링크
target_link_libraries(RacingGame PRIVATE Qt6::Widgets)
target_include_directories(RacingGame PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

# macOS에서 번들 제거 (실행 파일로 만들기)
if(APPLE)
    set_target_properties(RacingGame PROPERTIES
        MACOSX_BUNDLE FALSE
    )
endif()
