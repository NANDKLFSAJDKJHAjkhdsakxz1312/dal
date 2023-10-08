cmake_minimum_required(VERSION 3.5)
include(GNUInstallDirs)

project(dal)
include(version.cmake)

MESSAGE(STATUS "SDK_ROOT: $ENV{SDKTARGETSYSROOT}")

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O0 -std=c++17 -g")

include_directories(${PROJECT_SOURCE_DIR}/dal/include)
include_directories(${PROJECT_SOURCE_DIR}/dal_utils/include)
include_directories(${PROJECT_SOURCE_DIR}/dal_fastdds/include)
include_directories(${PROJECT_SOURCE_DIR}/dal_cyclonedds/include)
if(${BUILD_RTIDDS})
include_directories(${PROJECT_SOURCE_DIR}/dal_rticonnextdds/include)
endif()
# include_directories(${PROJECT_SOURCE_DIR}/dal_greenstonedds/include)
# include_directories(${PROJECT_SOURCE_DIR}/dal_greenstonedds/include/greenstoneDDS)

if(CMAKE_SYSTEM_PROCESSOR MATCHES "x86_64" OR CMAKE_HOST_SYSTEM_PROCESSOR  MATCHES "aarch64")
    include_directories(${CMAKE_INCLUDE_PATH})
    link_directories(${CMAKE_LIBRARY_PATH})
endif()

add_subdirectory(dal)
add_subdirectory(dal_utils)
add_subdirectory(dal_msg)
add_subdirectory(dal_msg_gen)
add_subdirectory(dal_fastdds)
add_subdirectory(dal_cyclonedds)
if(${BUILD_RTIDDS})
add_subdirectory(dal_rticonnextdds)
endif()
# add_subdirectory(dal_greenstonedds)
add_subdirectory(TestCases)


