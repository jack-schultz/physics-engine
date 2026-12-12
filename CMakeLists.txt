cmake_minimum_required(VERSION 3.20)
project(physics-engine)

set(CMAKE_CXX_STANDARD 20)

find_package(SDL3 REQUIRED CONFIG)

add_executable(physics-engine main.cpp)
target_link_libraries(physics-engine PRIVATE SDL3::SDL3)
