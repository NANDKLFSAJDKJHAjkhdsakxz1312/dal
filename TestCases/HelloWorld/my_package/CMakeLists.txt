cmake_minimum_required(VERSION 3.5)
include(GNUInstallDirs)

project(lib_package)

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O0 -std=c++17 -g")

add_library(my_package__dalidl_typesupport_cpp SHARED
    /home/zhanghui/workspace/hmw/dal_msg/src/dcutils/src/strdup.c
    /home/zhanghui/workspace/hmw/dal_msg/src/dcutils/src/snprintf.c
    /home/zhanghui/workspace/hmw/dal_msg/src/dcutils/src/allocator.c
    /home/zhanghui/workspace/hmw/dal_msg/src/dcutils/src/shared_library.c
    /home/zhanghui/workspace/hmw/dal_msg/src/dcutils/src/error_handling.c
    /home/zhanghui/workspace/hmw/dal_msg/src/dcpputils/src/shared_library.cpp
    /home/zhanghui/workspace/hmw/dal_msg/src/dalidl_typesupport/dalidl_typesupport_cpp/src/identifier.cpp
    /home/zhanghui/workspace/hmw/dal_msg/src/dalidl_typesupport/dalidl_typesupport_cpp/src/message_type_support_dispatch.cpp
    /home/zhanghui/workspace/hmw/dal_msg_gen/build/my_package/dalidl_typesupport_cpp/my_package/msg/all_type_under__type_support.cpp
    /home/zhanghui/workspace/hmw/dal_msg_gen/build/my_package/dalidl_typesupport_cpp/my_package/msg/all_type__type_support.cpp
)

target_include_directories(my_package__dalidl_typesupport_cpp PUBLIC
    /home/zhanghui/workspace/hmw/dal_msg/include/dcutils
    /home/zhanghui/workspace/hmw/dal_msg/include/dcpputils
    /home/zhanghui/workspace/hmw/dal_msg/include/dalidl
    /home/zhanghui/workspace/hmw/dal_msg/include/dalidl/dalidl_runtime_c
    /home/zhanghui/workspace/hmw/dal_msg/include/dalidl/dalidl_runtime_cpp
    /home/zhanghui/workspace/hmw/dal_msg/include/dalidl_typesupport
    /home/zhanghui/workspace/hmw/dal_msg/include/dalidl_typesupport_interface
    /home/zhanghui/workspace/hmw/dal_msg_gen/build/my_package/dalidl_generator_cpp
)

add_library(my_package__dalidl_typesupport_fastrtps_cpp SHARED
    /home/zhanghui/workspace/hmw/dal_msg/src/dcutils/src/strdup.c
    /home/zhanghui/workspace/hmw/dal_msg/src/dalidl/dalidl_runtime_c/src/message_type_support.c
    /home/zhanghui/workspace/hmw/dal_msg/src/dalidl_typesupport/dalidl_typesupport_cpp/src/identifier.cpp
    /home/zhanghui/workspace/hmw/dal_msg/src/dalidl_typesupport/dalidl_typesupport_cpp/src/message_type_support_dispatch.cpp
    /home/zhanghui/workspace/hmw/dal_msg/src/dalidl_typesupport_fastrtps/dalidl_typesupport_fastrtps_cpp/src/identifier.cpp
    /home/zhanghui/workspace/hmw/dal_msg_gen/build/my_package/dalidl_typesupport_fastrtps_cpp/my_package/msg/detail/dds_fastrtps/all_type_under__type_support.cpp
    /home/zhanghui/workspace/hmw/dal_msg_gen/build/my_package/dalidl_typesupport_fastrtps_cpp/my_package/msg/detail/dds_fastrtps/all_type__type_support.cpp
)

target_link_libraries(my_package__dalidl_typesupport_fastrtps_cpp fastrtps fastcdr)

target_include_directories(my_package__dalidl_typesupport_fastrtps_cpp PUBLIC
    /home/zhanghui/workspace/hmw/dal_msg/include/dcutils
    /home/zhanghui/workspace/hmw/dal_msg/include/dcpputils
    /home/zhanghui/workspace/hmw/dal_msg/include/dalidl
    /home/zhanghui/workspace/hmw/dal_msg/include/dalidl/dalidl_runtime_c
    /home/zhanghui/workspace/hmw/dal_msg/include/dalidl/dalidl_runtime_cpp
    /home/zhanghui/workspace/hmw/dal_msg/include/dalidl_typesupport
    /home/zhanghui/workspace/hmw/dal_msg/include/dalidl_typesupport_fastrtps
    /home/zhanghui/workspace/hmw/dal_msg/include/dalidl_typesupport_interface
    /home/zhanghui/workspace/hmw/dal_msg_gen/build/my_package/dalidl_generator_cpp
    /home/zhanghui/workspace/hmw/dal_msg_gen/build/my_package/dalidl_typesupport_fastrtps_cpp
)

add_library(my_package__dalidl_typesupport_introspection_cpp SHARED
    /home/zhanghui/workspace/hmw/dal_msg/src/dalidl/dalidl_runtime_c/src/message_type_support.c
    /home/zhanghui/workspace/hmw/dal_msg/src/dalidl_typesupport/dalidl_typesupport_cpp/src/identifier.cpp
    /home/zhanghui/workspace/hmw/dal_msg/src/dalidl/dalidl_typesupport_introspection_cpp/src/identifier.cpp
    /home/zhanghui/workspace/hmw/dal_msg/src/dalidl_typesupport/dalidl_typesupport_cpp/src/message_type_support_dispatch.cpp
    /home/zhanghui/workspace/hmw/dal_msg_gen/build/my_package/dalidl_typesupport_introspection_cpp/my_package/msg/detail/all_type_under__type_support.cpp
    /home/zhanghui/workspace/hmw/dal_msg_gen/build/my_package/dalidl_typesupport_introspection_cpp/my_package/msg/detail/all_type__type_support.cpp
)

target_include_directories(my_package__dalidl_typesupport_introspection_cpp PUBLIC
    /home/zhanghui/workspace/hmw/dal_msg/include/dcutils
    /home/zhanghui/workspace/hmw/dal_msg/include/dcpputils
    /home/zhanghui/workspace/hmw/dal_msg/include/dalidl
    /home/zhanghui/workspace/hmw/dal_msg/include/dalidl/dalidl_runtime_c
    /home/zhanghui/workspace/hmw/dal_msg/include/dalidl/dalidl_runtime_cpp
    /home/zhanghui/workspace/hmw/dal_msg/include/dalidl_typesupport
    /home/zhanghui/workspace/hmw/dal_msg/include/dalidl_typesupport_interface
    /home/zhanghui/workspace/hmw/dal_msg/include/dalidl_typesupport_introspection
    /home/zhanghui/workspace/hmw/dal_msg_gen/build/my_package/dalidl_generator_cpp
    /home/zhanghui/workspace/hmw/dal_msg_gen/build/my_package/dalidl_typesupport_introspection_cpp
)
