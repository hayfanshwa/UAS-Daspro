cmake_minimum_required(VERSION 3.16)
project(Taskly LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(Taskly
    main.cpp

    model/task.h
    model/task.cpp

    ui-cpp/konversi/konversi.h
    ui-cpp/konversi/konversi.cpp

    ui-cpp/ui/mainwindow.h
    ui-cpp/ui/mainwindow.cpp

    ui-cpp/page/dashboard.cpp
    ui-cpp/page/daftartugas.cpp
    ui-cpp/page/history.cpp
    ui-cpp/page/pengaturan.cpp
)

target_include_directories(Taskly PRIVATE
    model
    ui-cpp/konversi
    ui-cpp/ui
)

target_link_libraries(Taskly PRIVATE Qt6::Widgets)
