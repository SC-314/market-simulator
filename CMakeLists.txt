cmake_minimum_required(VERSION 4.0)

project(market-simulator)

set (CMAKE_CXX_STANDARD 17)

add_executable(simulator main.cpp OrderEngine.cpp)

target_compile_options(simulator PRIVATE -Wall -Wextra -Wshadow)