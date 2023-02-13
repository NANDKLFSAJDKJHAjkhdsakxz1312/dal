cmake_minimum_required(VERSION 3.5)

project(hmw-test)

add_executable(hmw_test_allocator 
    test_allocator.cc)

target_link_libraries(hmw_test_allocator
    gtest
    gtest_main
    pthread
    hmw
)