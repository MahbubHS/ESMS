cmake_minimum_required(VERSION 3.10)
project(ESMS CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
add_executable(esms
    src/main.cpp src/menu.cpp src/auth.cpp src/event.cpp src/registration.cpp src/csv_handler.cpp
    src/data_structures.cpp src/utils.cpp)
target_include_directories(esms PRIVATE include)
