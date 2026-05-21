cmake_minimum_required(VERSION 4.0)
project(Bilet6)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

qt_add_executable(Bilet6 main.cpp
        Lista.h
        Lista.cpp
        MainWindow.h
        MainWindow.cpp)
target_link_libraries(Bilet6 PRIVATE Qt6::Widgets)
