cmake_minimum_required(VERSION 3.5)

project(TestCases)

add_subdirectory(HelloWorld)
# add_subdirectory(SecureHelloWorld)

install(DIRECTORY
        ./HelloWorld
        ./SecureHelloWorld
        DESTINATION ${CMAKE_INSTALL_BINDIR}/autoplt/demos/bst-hanhai-dal-demo/)

