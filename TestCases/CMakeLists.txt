cmake_minimum_required(VERSION 3.5)

project(TestCases)

add_executable(example_HelloWorld
    example_HelloWorld.cpp
)

target_link_libraries(example_HelloWorld hmw)

add_subdirectory(Helloworld)
