cmake_minimum_required(VERSION 3.5)

project(hmw-test)

add_executable(hmw_test_allocator
    test_allocator.cc)

add_executable(hmw_test_sequence
    test_sequence.cc)

add_executable(hmw_test_qos_policy
    test_qos_policy.cc)

target_link_libraries(hmw_test_allocator gtest gtest_main pthread hmw)
target_link_libraries(hmw_test_sequence gtest gtest_main pthread hmw)
target_link_libraries(hmw_test_qos_policy gtest gtest_main pthread hmw)

install(TARGETS hmw_test_allocator hmw_test_sequence hmw_test_qos_policy
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}/hmw/hmw/test)