cmake_minimum_required(VERSION 3.10)
include(GNUInstallDirs)

project(underlaymessage-cyclonedds)

file(GLOB SRCS
    "${PROJECT_SOURCE_DIR}/*.c"
    "${PROJECT_SOURCE_DIR}/*.cpp")

add_library(hmw-underlaymessage-cyclonedds SHARED
    ${SRCS}
)