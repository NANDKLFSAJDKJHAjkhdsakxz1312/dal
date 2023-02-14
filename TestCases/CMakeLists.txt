cmake_minimum_required(VERSION 3.5)

project(TestCases)

add_executable(example_HelloWorld
    example_HelloWorld.cpp
)

add_executable(qos_policy_test
    qos_policy_test.cc
)

add_executable(sequence_test
    sequence_test.cc
)

target_link_libraries(sequence_test hmw)

target_link_libraries(example_HelloWorld hmw fastrtps)
