cmake_minimum_required(VERSION 3.16)
project(Practice05 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 6.2 REQUIRED COMPONENTS Widgets)

add_executable(Practice05 WIN32
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    arithmetic.cpp
    arithmetic.h
)
target_link_libraries(Practice05 PRIVATE Qt6::Widgets)

if(MSVC)
    target_compile_options(Practice05 PRIVATE /utf-8)
endif()
