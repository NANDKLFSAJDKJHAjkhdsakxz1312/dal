cmake_minimum_required(VERSION 3.10)

project(hmw_fastdds)

add_library(hmw_fastdds SHARED
    src/hmw.cpp)

# install(TARGETS hmw_fastdds
#         LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR})


