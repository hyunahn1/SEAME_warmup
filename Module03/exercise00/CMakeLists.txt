cmake_minimum_required(VERSION 3.16)

project(PhonebookQt LANGUAGES CXX)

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

find_package(Qt6 REQUIRED COMPONENTS Widgets)

qt_standard_project_setup()

add_executable(phonebook
  main.cpp
  MainWindow.cpp
  Contact.cpp
  ContactList.cpp
)

target_link_libraries(phonebook PRIVATE Qt6::Widgets)
target_include_directories(phonebook PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
