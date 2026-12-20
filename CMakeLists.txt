cmake_minimum_required(VERSION 3.21)
project(Webcode VERSION 0.2.0 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)
find_package(Qt6 6.4 REQUIRED COMPONENTS Widgets WebEngineWidgets)
qt_add_executable(Webcode WIN32
 src/main.cpp
 resources/webcode.rc
 src/mainwindow.h src/mainwindow.cpp
 src/learndialog.h src/learndialog.cpp
 src/codeeditor.h src/codeeditor.cpp
 resources/webcode.qrc
)
target_link_libraries(Webcode PRIVATE Qt6::Widgets Qt6::WebEngineWidgets)
if(MSVC)
 target_compile_options(Webcode PRIVATE /W4 /permissive-)
else()
 target_compile_options(Webcode PRIVATE -Wall -Wextra -Wpedantic)
endif()
