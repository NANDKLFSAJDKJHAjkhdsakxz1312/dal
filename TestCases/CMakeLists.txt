cmake_minimum_required(VERSION 3.5)

project(TestCases)

add_subdirectory(HelloWorld)

install(DIRECTORY ./HelloWorld
        DESTINATION ${CMAKE_INSTALL_BINDIR}/autoplt/demos/bst-hanhai-dal-demo/)

