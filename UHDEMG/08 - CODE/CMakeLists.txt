cmake_minimum_required(VERSION 3.20)

project(UHDEMG LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

qt_standard_project_setup()

qt_add_executable(UHDEMG
    src/main.cpp
    src/mainwindow.cpp
    src/configurationpage.cpp
)

target_include_directories(UHDEMG PRIVATE include)

target_link_libraries(UHDEMG PRIVATE Qt6::Widgets)