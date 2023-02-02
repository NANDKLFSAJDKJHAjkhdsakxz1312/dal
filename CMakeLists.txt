cmake_minimum_required(VERSION 3.5)

project(hmw)

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O0 -std=c++17 -g")

include_directories(${PROJECT_SOURCE_DIR}/hmw/include)

add_subdirectory(hmw)
add_subdirectory(hmw_fastdds)


