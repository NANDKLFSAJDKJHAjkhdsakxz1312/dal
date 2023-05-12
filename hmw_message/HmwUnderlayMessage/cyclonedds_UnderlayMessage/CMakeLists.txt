<<<<<<< HEAD
cmake_minimum_required(VERSION 3.10)
include(GNUInstallDirs)

project(underlaymessage-cyclonedds)

file(GLOB SRCS
    "${PROJECT_SOURCE_DIR}/*.c"
    "${PROJECT_SOURCE_DIR}/*.cpp")

add_library(hmw-underlaymessage-cyclonedds SHARED
    ${SRCS}
=======
cmake_minimum_required(VERSION 3.10)
include(GNUInstallDirs)

project(underlaymessage-cyclonedds)

file(GLOB SRCS
    "${PROJECT_SOURCE_DIR}/*.c"
    "${PROJECT_SOURCE_DIR}/*.cpp")

add_library(hmw-underlaymessage-cyclonedds SHARED
    ${SRCS}
>>>>>>> 832d2261d41fa9b7212648c80c078f5b621bdfe1
)