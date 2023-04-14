cmake_minimum_required(VERSION 3.5)

project(hmw)

# To use std::thread in lib which is opened by dlopen, add this.
set(THREADS_PREFER_PTHREAD_FLAG ON)
find_package(Threads REQUIRED)

add_library(hmw SHARED
    src/version.c
    src/comm_function.cpp
    src/allocator.c
    src/utils.c
    src/string_sequence.c
    src/qos_policy.c)

target_link_libraries(hmw PUBLIC dl Threads::Threads)
add_subdirectory(test)

install(TARGETS hmw
        LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR})
install(DIRECTORY ${PROJECT_SOURCE_DIR}/include/
        DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

get_property( hmw_version GLOBAL PROPERTY hmw_version )
set_property(
    TARGET hmw
    PROPERTY VERSION ${hmw_version}
)
target_compile_definitions(hmw PRIVATE LIB_VERSION=\"Version:${hmw_version}\")
