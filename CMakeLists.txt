cmake_minimum_required(VERSION 3.16)
project(ScreenSnapper VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Widgets Gui)

qt_add_executable(ScreenSnapper
    main.cpp
    mainwindow.cpp
    mainwindow.h
    screenshotter.cpp
    screenshotter.h
    annotationeditor.cpp
    annotationeditor.h
)

target_link_libraries(ScreenSnapper PRIVATE Qt6::Core Qt6::Widgets Qt6::Gui)
