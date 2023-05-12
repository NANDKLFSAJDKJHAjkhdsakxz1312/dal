<<<<<<< HEAD
cmake_minimum_required(VERSION 3.10)
include(GNUInstallDirs)

project(underlaymessage-fastdds-compatible)

include_directories(
    ${PROJECT_SOURCE_DIR}
)

file(GLOB SRCS
    "${PROJECT_SOURCE_DIR}/*.cxx"
    "${PROJECT_SOURCE_DIR}/*.cpp"
    "${PROJECT_SOURCE_DIR}/*.c")

add_library(hmw-underlaymessage-compatible-fastdds SHARED
    ${SRCS}
)

=======
cmake_minimum_required(VERSION 3.10)
include(GNUInstallDirs)

project(underlaymessage-fastdds-compatible)

include_directories(
    ${PROJECT_SOURCE_DIR}
)

file(GLOB SRCS
    "${PROJECT_SOURCE_DIR}/*.cxx"
    "${PROJECT_SOURCE_DIR}/*.cpp"
    "${PROJECT_SOURCE_DIR}/*.c")

add_library(hmw-underlaymessage-compatible-fastdds SHARED
    ${SRCS}
)

>>>>>>> 832d2261d41fa9b7212648c80c078f5b621bdfe1
target_link_libraries(hmw-underlaymessage-compatible-fastdds fastcdr fastrtps)