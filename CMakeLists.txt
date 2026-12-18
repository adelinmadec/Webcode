cmake_minimum_required(VERSION 3.21)
project(Webcode VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 6.4 REQUIRED COMPONENTS Widgets WebEngineWidgets)

qt_add_executable(Webcode
    src/main.cpp
    src/mainwindow.h
    src/mainwindow.cpp
    src/codeeditor.h
    src/codeeditor.cpp
)

target_link_libraries(Webcode PRIVATE
    Qt6::Widgets
    Qt6::WebEngineWidgets
)

if(WIN32)
    set_target_properties(Webcode PROPERTIES WIN32_EXECUTABLE TRUE)
endif()
