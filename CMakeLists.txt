cmake_minimum_required(VERSION 3.16)
project(BreadOvenSimulator VERSION 1.0.0 LANGUAGES CXX)

if(NOT CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    message(FATAL_ERROR "This project uses <bits/stdc++.h> and requires GCC or MinGW-w64 g++.")
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(scheduling_core
    src/OrderManager.cpp
    src/SchedulerUtils.cpp
    src/schedulers/FCFS.cpp
    src/schedulers/SJF.cpp
    src/schedulers/SRTF.cpp
    src/schedulers/Priority.cpp
    src/schedulers/RoundRobin.cpp
)

target_include_directories(scheduling_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

target_compile_options(scheduling_core PRIVATE -Wall -Wextra -Wpedantic)

add_executable(BreadOvenSimulator src/main.cpp)
target_link_libraries(BreadOvenSimulator PRIVATE scheduling_core)

include(CTest)
if(BUILD_TESTING)
    add_executable(scheduler_tests tests/test_schedulers.cpp)
    target_link_libraries(scheduler_tests PRIVATE scheduling_core)
    add_test(NAME SchedulerTests COMMAND scheduler_tests)
endif()
