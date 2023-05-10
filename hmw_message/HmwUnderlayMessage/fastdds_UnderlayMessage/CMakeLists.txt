cmake_minimum_required(VERSION 3.10)
include(GNUInstallDirs)

project(underlaymessage-fastdds)

include_directories(
    ${PROJECT_SOURCE_DIR}
)

file(GLOB SRCS
    "${PROJECT_SOURCE_DIR}/*.cxx"
    "${PROJECT_SOURCE_DIR}/*.cpp"
    "${PROJECT_SOURCE_DIR}/*.c")

add_library(hmw-underlaymessage-fastdds SHARED
    ${SRCS}
)

target_link_libraries(hmw-underlaymessage-fastdds fastcdr fastrtps)