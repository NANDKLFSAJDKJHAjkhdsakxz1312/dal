cmake_minimum_required(VERSION 3.5)

project(hmw_message)

add_subdirectory(HmwUnderlayMessage)

install(DIRECTORY ${PROJECT_SOURCE_DIR}/include/
        DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})