cmake_minimum_required(VERSION 3.10)

project(hmw)

# This cmake version doesnt support CMAKE_INSTALL_INCLUDEDIR.
# So set it manually.
set(CMAKE_INSTALL_INCLUDEDIR include) 

# To use std::thread in lib which is opened by dlopen, add this.
set(THREADS_PREFER_PTHREAD_FLAG ON)
find_package(Threads REQUIRED)

add_library(hmw SHARED
    src/init.c
    src/comm_function.cpp
    src/allocators.c
    src/utils.c)

target_link_libraries(hmw PUBLIC dl Threads::Threads)

install(TARGETS hmw
        LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR})

install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR} FILES_MATCHING PATTERN "*.h")
