cmake_minimum_required(VERSION 3.5)

project(hmw_utils)

add_library(hmw_utils SHARED
    src/StrHelper.cpp
    src/MsgLibLoader.cpp
)

target_include_directories(hmw_utils PUBLIC
    include/
    ${PROJECT_SOURCE_DIR}/../hmw_msg/
)

target_link_libraries(hmw_utils
    hmw
)

add_subdirectory(test)
