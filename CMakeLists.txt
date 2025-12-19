cmake_minimum_required(VERSION 3.5)
project(ProcessDashboardPro)

set(CMAKE_CXX_STANDARD 17)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt5 REQUIRED COMPONENTS Widgets Charts)

add_executable(ProcessDashboardPro
    main.cpp
    dashboard.cpp
    dashboard.h
    processreader.cpp
    processreader.h
)

target_link_libraries(ProcessDashboardPro
    Qt5::Widgets
    Qt5::Charts
)
