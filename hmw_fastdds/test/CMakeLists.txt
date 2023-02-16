cmake_minimum_required(VERSION 3.5)

project(hmw-fastdds-test)

add_executable(hmw_test_convert
    test_convert.cc)

target_link_libraries(hmw_test_convert
    gtest
    gtest_main
    pthread
    hmw
    fastrtps
)