cmake_minimum_required(VERSION 3.5)

project(dal_utils)

add_library(dal_utils SHARED
    src/StrHelper.cpp
    src/MsgLibLoader.cpp
)

target_include_directories(dal_utils PUBLIC
    include/
    ${PROJECT_SOURCE_DIR}/../dal_msg/
)

target_link_libraries(dal_utils
    dal
)

add_subdirectory(test)

install(TARGETS dal_utils
        LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR})
