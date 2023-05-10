cmake_minimum_required(VERSION 3.10)
include(GNUInstallDirs)

project(underlaymessage-greenstonedds)

include_directories(
    ${PROJECT_SOURCE_DIR}
	$ENV{PKG_CONFIG_SYSROOT_DIR}/usr/include/greenstoneDDS
	$ENV{PKG_CONFIG_SYSROOT_DIR}/usr/include/greenstoneDDS/dcps
	$ENV{PKG_CONFIG_SYSROOT_DIR}/usr/include/greenstoneDDS/rtps
)

file(GLOB SRCS
    "${PROJECT_SOURCE_DIR}/*.cpp"
    )

add_library(hmw-underlaymessage-greenstonedds SHARED
    ${SRCS}
)

target_link_libraries(hmw-underlaymessage-greenstonedds greenstone-DCPS)
