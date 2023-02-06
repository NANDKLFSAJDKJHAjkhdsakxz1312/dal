cmake_minimum_required(VERSION 3.5)

project(hmw-test-case)

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O0 -std=c++17 -g")

add_executable(example_HelloWorld
example_HelloWorld.cpp
)

target_link_libraries(example_HelloWorld hmw fastrtps)
