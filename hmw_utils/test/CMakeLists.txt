cmake_minimum_required(VERSION 3.5)

project(hmw_utils_test)

add_executable(hmw_utils_test_str_helper
    test_str_helper.cpp)

set(test_libs gtest gtest_main pthread)
target_link_libraries(hmw_utils_test_str_helper hmw hmw_utils ${test_libs})