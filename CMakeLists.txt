cmake_minimum_required(VERSION 3.16)
project(Taskly LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(Taskly
    main.cpp

    task.h
    task.cpp

    mainwindow.h
    mainwindow.cpp

    dashboard.cpp
    daftartugas.cpp
    history.cpp
    pengaturan.cpp

    konversi.h
    konversi.cpp
)

target_link_libraries(Taskly PRIVATE Qt6::Widgets)
