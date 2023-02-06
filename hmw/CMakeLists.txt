cmake_minimum_required(VERSION 3.10)

project(hmw)

# This cmake version doesnt support CMAKE_INSTALL_INCLUDEDIR.
# So set it manually.
set(CMAKE_INSTALL_INCLUDEDIR include) 

add_library(hmw SHARED
    src/init.c
    src/comm_function.c
    src/allocators.c
    src/utils.c)

target_link_libraries(hmw dl)

install(TARGETS hmw
        LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR})

install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR} FILES_MATCHING PATTERN "*.h")
