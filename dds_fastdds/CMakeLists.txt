cmake_minimum_required(VERSION 3.10)

project(dds_fastdds)

add_library(dds_fastdds SHARED
    src/dds.cpp)

target_include_directories(dds_fastdds PUBLIC
  "${CMAKE_INSTALL_PREFIX}/include/")

install(TARGETS dds_fastdds
        LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR})


