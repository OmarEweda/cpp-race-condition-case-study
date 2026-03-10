cmake_minimum_required(VERSION 3.16)
project(RaceConditionCaseStudy)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(
    include
)

add_executable(flawed
    src/flawed_version.cpp
)

add_executable(fixed
    src/fixed_version.cpp
)

add_executable(mutex
    src/mutex_version.cpp
)

add_executable(deadlock
    src/deadlock_version.cpp
)

add_executable(deadlock_fixed
    src/deadlock_fixed_version.cpp
)

add_executable(compare
    src/compare_performance.cpp
)