cmake_minimum_required(VERSION 3.20)
project(LearnCpp LANGUAGES CXX)

add_executable(main main.cpp)
set_target_properties(main PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED TRUE
)
