cmake_minimum_required(VERSION 3.5)

project(hmw-fastdds-test)

add_executable(hmw_test_convert_statusmask
    ${PROJECT_SOURCE_DIR}/../src/statusmask_convert.cpp
    test_convert_statusmask.cc)

add_executable(hmw_test_convert_status
    ${PROJECT_SOURCE_DIR}/../src/status_convert.cpp
    test_convert_status.cc)

add_executable(hmw_test_convert_qos
    ${PROJECT_SOURCE_DIR}/../src/qos_convert.cpp
    test_convert_qos.cc)

add_executable(hmw_test_convert_ret_type
    ${PROJECT_SOURCE_DIR}/../src/ret_type_convert.cpp
    test_convert_ret_type.cc)

target_link_libraries(hmw_test_convert_statusmask
    gtest
    gtest_main
    pthread
    hmw
    fastrtps
)

target_link_libraries(hmw_test_convert_status
    gtest
    gtest_main
    pthread
    hmw
    fastrtps
)

target_link_libraries(hmw_test_convert_qos
    gtest
    gtest_main
    pthread
    hmw
    fastrtps
)

target_link_libraries(hmw_test_convert_ret_type
    gtest
    gtest_main
    pthread
    hmw
    fastrtps
)
