cmake_minimum_required(VERSION 3.5)

project(dal_utils_test)

add_executable(dal_utils_test_str_helper
    test_str_helper.cpp)

set(test_libs gtest gtest_main pthread)
target_link_libraries(dal_utils_test_str_helper dal dal_utils ${test_libs})