cmake_minimum_required(VERSION 3.10)
include(GNUInstallDirs)

project(underlaymessage-cyclonedds)

include_directories($ENV{SDKTARGETSYSROOT}/usr/include/cyclonedds)

file(GLOB SRCS
    "${PROJECT_SOURCE_DIR}/*.c"
    "${PROJECT_SOURCE_DIR}/*.cpp")

add_library(hmw_message_underlaymessage_cyclonedds SHARED
    ${SRCS}
)

target_link_libraries(hmw_message_underlaymessage_cyclonedds ddsc)

install(TARGETS hmw_message_underlaymessage_cyclonedds
        RUNTIME DESTINATION ${CMAKE_INSTALL_LIBDIR})