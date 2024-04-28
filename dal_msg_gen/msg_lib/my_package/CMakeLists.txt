cmake_minimum_required(VERSION 3.5)
include(GNUInstallDirs)

project(lib_package)

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O0 -std=c++17 -g")

add_library(my_package__dalidl_typesupport_cpp SHARED
    ${CMAKE_SOURCE_DIR}/dal_msg/src/dcutils/src/strdup.c
    ${CMAKE_SOURCE_DIR}/dal_msg/src/dcutils/src/snprintf.c
    ${CMAKE_SOURCE_DIR}/dal_msg/src/dcutils/src/allocator.c
    ${CMAKE_SOURCE_DIR}/dal_msg/src/dcutils/src/shared_library.c
    ${CMAKE_SOURCE_DIR}/dal_msg/src/dcutils/src/error_handling.c
    ${CMAKE_SOURCE_DIR}/dal_msg/src/dcpputils/src/shared_library.cpp
    ${CMAKE_SOURCE_DIR}/dal_msg/src/dalidl_typesupport/dalidl_typesupport_cpp/src/identifier.cpp
    ${CMAKE_SOURCE_DIR}/dal_msg/src/dalidl_typesupport/dalidl_typesupport_cpp/src/message_type_support_dispatch.cpp
    ./dalidl_typesupport_cpp/my_package/msg/all_type__type_support.cpp
    ./dalidl_typesupport_cpp/my_package/msg/all_type_under__type_support.cpp
)

target_include_directories(my_package__dalidl_typesupport_cpp PUBLIC
    ${CMAKE_SOURCE_DIR}/dal_msg/include/dcutils
    ${CMAKE_SOURCE_DIR}/dal_msg/include/dcpputils
    ${CMAKE_SOURCE_DIR}/dal_msg/include/dalidl
    ${CMAKE_SOURCE_DIR}/dal_msg/include/dalidl/dalidl_runtime_c
    ${CMAKE_SOURCE_DIR}/dal_msg/include/dalidl/dalidl_runtime_cpp
    ${CMAKE_SOURCE_DIR}/dal_msg/include/dalidl_typesupport
    ${CMAKE_SOURCE_DIR}/dal_msg/include/dalidl_typesupport_interface
    ./dalidl_generator_cpp
)

add_library(my_package__dalidl_typesupport_fastrtps_cpp SHARED
    ${CMAKE_SOURCE_DIR}/dal_msg/src/dcutils/src/strdup.c
    ${CMAKE_SOURCE_DIR}/dal_msg/src/dalidl/dalidl_runtime_c/src/message_type_support.c
    ${CMAKE_SOURCE_DIR}/dal_msg/src/dalidl_typesupport/dalidl_typesupport_cpp/src/identifier.cpp
    ${CMAKE_SOURCE_DIR}/dal_msg/src/dalidl_typesupport/dalidl_typesupport_cpp/src/message_type_support_dispatch.cpp
    ${CMAKE_SOURCE_DIR}/dal_msg/src/dalidl_typesupport_fastrtps/dalidl_typesupport_fastrtps_cpp/src/identifier.cpp
    ./dalidl_typesupport_fastrtps_cpp/my_package/msg/detail/dds_fastrtps/all_type__type_support.cpp
    ./dalidl_typesupport_fastrtps_cpp/my_package/msg/detail/dds_fastrtps/all_type_under__type_support.cpp
)

target_link_libraries(my_package__dalidl_typesupport_fastrtps_cpp fastrtps fastcdr)

target_include_directories(my_package__dalidl_typesupport_fastrtps_cpp PUBLIC
    ${CMAKE_SOURCE_DIR}/dal_msg/include/dcutils
    ${CMAKE_SOURCE_DIR}/dal_msg/include/dcpputils
    ${CMAKE_SOURCE_DIR}/dal_msg/include/dalidl
    ${CMAKE_SOURCE_DIR}/dal_msg/include/dalidl/dalidl_runtime_c
    ${CMAKE_SOURCE_DIR}/dal_msg/include/dalidl/dalidl_runtime_cpp
    ${CMAKE_SOURCE_DIR}/dal_msg/include/dalidl_typesupport
    ${CMAKE_SOURCE_DIR}/dal_msg/include/dalidl_typesupport_fastrtps
    ${CMAKE_SOURCE_DIR}/dal_msg/include/dalidl_typesupport_interface
    ./dalidl_generator_cpp
    ./dalidl_typesupport_fastrtps_cpp
)

add_library(my_package__dalidl_typesupport_introspection_cpp SHARED
    ${CMAKE_SOURCE_DIR}/dal_msg/src/dalidl/dalidl_runtime_c/src/message_type_support.c
    ${CMAKE_SOURCE_DIR}/dal_msg/src/dalidl_typesupport/dalidl_typesupport_cpp/src/identifier.cpp
    ${CMAKE_SOURCE_DIR}/dal_msg/src/dalidl/dalidl_typesupport_introspection_cpp/src/identifier.cpp
    ${CMAKE_SOURCE_DIR}/dal_msg/src/dalidl_typesupport/dalidl_typesupport_cpp/src/message_type_support_dispatch.cpp
    ./dalidl_typesupport_introspection_cpp/my_package/msg/detail/all_type__type_support.cpp
    ./dalidl_typesupport_introspection_cpp/my_package/msg/detail/all_type_under__type_support.cpp
)

target_include_directories(my_package__dalidl_typesupport_introspection_cpp PUBLIC
    ${CMAKE_SOURCE_DIR}/dal_msg/include/dcutils
    ${CMAKE_SOURCE_DIR}/dal_msg/include/dcpputils
    ${CMAKE_SOURCE_DIR}/dal_msg/include/dalidl
    ${CMAKE_SOURCE_DIR}/dal_msg/include/dalidl/dalidl_runtime_c
    ${CMAKE_SOURCE_DIR}/dal_msg/include/dalidl/dalidl_runtime_cpp
    ${CMAKE_SOURCE_DIR}/dal_msg/include/dalidl_typesupport
    ${CMAKE_SOURCE_DIR}/dal_msg/include/dalidl_typesupport_interface
    ${CMAKE_SOURCE_DIR}/dal_msg/include/dalidl_typesupport_introspection
    ./dalidl_generator_cpp
    ./dalidl_typesupport_introspection_cpp
)

install(TARGETS 
            my_package__dalidl_typesupport_cpp
            my_package__dalidl_typesupport_fastrtps_cpp
            my_package__dalidl_typesupport_introspection_cpp
        LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR})
