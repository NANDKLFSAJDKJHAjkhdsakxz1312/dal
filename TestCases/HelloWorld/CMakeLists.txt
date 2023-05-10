cmake_minimum_required(VERSION 3.5)

project(HelloWorld)

add_executable(hmw_testcase_talker
    test_talker.cc
    HmwUnderlayMessage.cpp
)
add_executable(hmw_testcase_listener
    test_listener.cc
    HmwUnderlayMessage.cpp
)

target_link_libraries(hmw_testcase_talker hmw)
target_link_libraries(hmw_testcase_listener hmw)

install(TARGETS
        hmw_testcase_talker hmw_testcase_listener
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}/hmw/TestCases/Helloworld)
install(DIRECTORY ./conf/
        DESTINATION ${CMAKE_INSTALL_BINDIR}/hmw/TestCases/Helloworld/conf)