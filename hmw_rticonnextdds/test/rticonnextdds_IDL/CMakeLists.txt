cmake_minimum_required(VERSION 3.10)
include(GNUInstallDirs)
project(rticonnextdds_IDL)

include_directories(${PROJECT_SOURCE_DIR})

file(GLOB SRCS "${PROJECT_SOURCE_DIR}/*.cxx")
add_library(rti_hello_world ${SRCS})

target_link_libraries(rti_hello_world nddscpp nddsc nddscore)

install(TARGETS 
    rti_hello_world DESTINATION 
    LIBRARY DESTINATION ${CMAKE_INSTALL_BINDIR}/hmw_rticonnextdds/test)