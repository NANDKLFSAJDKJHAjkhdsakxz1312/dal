cmake_minimum_required(VERSION 3.5)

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
    src/allocator.c
    src/utils.c
    src/sequence_base_new.cc
    src/string_sequence.c
    src/qos_policy.c)

target_link_libraries(hmw PUBLIC dl Threads::Threads)

add_subdirectory(test)
