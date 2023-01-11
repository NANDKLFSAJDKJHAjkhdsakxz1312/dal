cmake_minimum_required(VERSION 3.5)

project(dds-abstract-layer)

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O0 -std=c++17 -g")
set(CMAKE_INSTALL_PREFIX "/home/mj/dds_abs/install_dir")
set(CMAKE_INSTALL_INCLUDEDIR include)

add_subdirectory(dds)
add_subdirectory(dds_fastdds)


