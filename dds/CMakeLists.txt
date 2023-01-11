cmake_minimum_required(VERSION 3.10)

project(dds)

# message(WARNING ".........${CMAKE_CURRENT_SOURCE_DIR}/include/dds")
# message(WARNING ".........${CMAKE_CURRENT_SOURCE_DIR}")
# message(WARNING "${CMAKE_INSTALL_LIBDIR}")
# message(WARNING "${CMAKE_INSTALL_BINDIR}")
# message(WARNING "........${CMAKE_INSTALL_INCLUDEDIR}")

add_library(dds SHARED
    src/init.c
    src/comm_function.cpp)

target_include_directories(${PROJECT_NAME} PUBLIC
  "${CMAKE_CURRENT_SOURCE_DIR}/include/")
target_link_libraries(dds dl)

install(TARGETS dds
        LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR})

install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR} FILES_MATCHING PATTERN "*.h")


