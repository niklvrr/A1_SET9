cmake_minimum_required(VERSION 3.14)
project(a1_string_sorts LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(experiment
    main.cpp
    string_generator.cpp
    string_sort_tester.cpp
    standard_sorts.cpp
    string_sorts.cpp
)
