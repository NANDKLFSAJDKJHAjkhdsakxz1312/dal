cmake_minimum_required(VERSION 3.5)
include(GNUInstallDirs)

project(hmw)
include(version.cmake)

MESSAGE(STATUS "SDK_ROOT: $ENV{SDKTARGETSYSROOT}")

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O0 -std=c++17 -g")
set(CMAKE_INSTALL_PREFIX $ENV{SDKTARGETSYSROOT}/usr)

include_directories(${PROJECT_SOURCE_DIR}/hmw/include)
include_directories(${PROJECT_SOURCE_DIR}/hmw_fastdds/include)
include_directories(${PROJECT_SOURCE_DIR}/hmw_greenstonedds/include)
include_directories(${PROJECT_SOURCE_DIR}/hmw_greenstonedds/include/greenstoneDDS)
include_directories(${PROJECT_SOURCE_DIR}/hmw_cyclonedds/include)

add_subdirectory(hmw)
add_subdirectory(hmw_fastdds)
add_subdirectory(hmw_greenstonedds)
add_subdirectory(hmw_cyclonedds)

# 包管理
list(APPEND CMAKE_MODULE_PATH "$ENV{SDKTARGETSYSROOT}/usr/share/cmake/Modules")
find_package(fidl REQUIRED MODULE)

# 本模块提供的接口
idlGeneratorAndInstall("YES"
        "lib"
        ""
        "${CMAKE_CURRENT_SOURCE_DIR}/hmw_idl/hmw.fidl" 
        "${CMAKE_INSTALL_INCLUDEDIR}/hmw/hmw_idl"
        "")

# 本模块依赖的其他接口
# idlGeneratorAndInstall("NO"
#         "lib"
#         ""
#         "$ENV{PKG_CONFIG_SYSROOT_DIR}/usr/include/autoplt/adsp-com_idl/adsp-com.fidl"
#         "${CMAKE_INSTALL_INCLUDEDIR}/bridge/hmw/hmw_idl"
#         "")
# idlGeneratorAndInstall("NO"
#         "lib"
#         ""
#         "$ENV{PKG_CONFIG_SYSROOT_DIR}/usr/include/autoplt/adsp-log_idl/dasp-log.fidl"
#         "${CMAKE_INSTALL_INCLUDEDIR}/bridge/hmw/hmw_idl"
#         "")
