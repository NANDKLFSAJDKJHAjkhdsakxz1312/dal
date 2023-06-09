cmake_minimum_required(VERSION 3.5)
include(GNUInstallDirs)

project(hmw)
include(version.cmake)

MESSAGE(STATUS "SDK_ROOT: $ENV{SDKTARGETSYSROOT}")

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O0 -std=c++17 -g")

if(CMAKE_EXTRA_SYSTEM MATCHES LINUX)
    add_definitions(-DRTI_UNIX)
else()
    add_definitions(-DRTI_QNX)
endif()

include_directories(${PROJECT_SOURCE_DIR}/hmw/include)
# include_directories(${PROJECT_SOURCE_DIR}/hmw_fastdds/include)
# include_directories(${PROJECT_SOURCE_DIR}/hmw_greenstonedds/include)
# include_directories(${PROJECT_SOURCE_DIR}/hmw_greenstonedds/include/greenstoneDDS)
# include_directories(${PROJECT_SOURCE_DIR}/hmw_cyclonedds/include)
include_directories($ENV{NDDSHOME}/include)
include_directories($ENV{NDDSHOME}/include/ndds)
include_directories(${PROJECT_SOURCE_DIR}/hmw_message/include)

add_subdirectory(hmw)
# add_subdirectory(hmw_fastdds)
# add_subdirectory(hmw_greenstonedds)
# add_subdirectory(hmw_cyclonedds)
add_subdirectory(hmw_rticonnextdds)
add_subdirectory(hmw_message)
add_subdirectory(TestCases)


