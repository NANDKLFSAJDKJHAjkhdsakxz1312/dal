cmake_minimum_required(VERSION 3.5)

project(HelloWorld)

include_directories(${PROJECT_SOURCE_DIR}/dalidl_generator_cpp)

add_executable(dal_testcase_secure_talker
    test_talker.cc
)
add_executable(dal_testcase_secure_listener
    test_listener.cc
)

target_link_libraries(dal_testcase_secure_talker dal )
target_link_libraries(dal_testcase_secure_listener dal )

install(TARGETS
        dal_testcase_secure_talker
        dal_testcase_secure_listener
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}/examples/bst-hanhai-dal-demo/SecureHelloWorld)
install(DIRECTORY
        ./conf
        ./certs
        DESTINATION ${CMAKE_INSTALL_BINDIR}/examples/bst-hanhai-dal-demo/SecureHelloWorld)
