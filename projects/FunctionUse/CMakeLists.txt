cmake_minimum_required(VERSION 3.10)
project(lab5_functions C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

find_package(OpenMP)

add_executable(task1 task1_functions.c)
add_executable(task2 task2_roots.c)
add_executable(task3 task3_integral.c)

target_link_libraries(task1 m)
target_link_libraries(task2 m)
target_link_libraries(task3 m)

if(OpenMP_C_FOUND)
    target_link_libraries(task3 OpenMP::OpenMP_C)
endif()
