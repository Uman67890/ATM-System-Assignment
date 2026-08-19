cmake_minimum_required(VERSION 3.16)

project(atm_system LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

qt_standard_project_setup()

qt_add_executable(atm_system
    main.cpp
)

target_link_libraries(atm_system PRIVATE
    Qt6::Widgets
)