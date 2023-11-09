cmake_minimum_required(VERSION 3.5)
include(GNUInstallDirs)

project(dal_msg_test)

add_library(mj_interfaces__rosidl_typesupport_cpp SHARED
    ${PROJECT_SOURCE_DIR}/depends/rosidl_typesupport_cpp/mj_interfaces/msg/mjtype__type_support.cpp
    ${PROJECT_SOURCE_DIR}/depends/rosidl_typesupport_cpp/mj_interfaces/msg/mjtypeunder__type_support.cpp
)

target_include_directories(mj_interfaces__rosidl_typesupport_cpp PUBLIC
    ${PROJECT_SOURCE_DIR}/../../dal_msg/include/rosidl
    ${PROJECT_SOURCE_DIR}/../../dal_msg/include/rosidl/rosidl_runtime_c
    ${PROJECT_SOURCE_DIR}/../../dal_msg/include/rosidl/rosidl_runtime_cpp
    ${PROJECT_SOURCE_DIR}/../../dal_msg/include/rosidl_typesupport
    ${PROJECT_SOURCE_DIR}/../../dal_msg/include/rosidl_typesupport_interface
    ${PROJECT_SOURCE_DIR}/depends/rosidl_generator_cpp
)

add_library(mj_interfaces__rosidl_typesupport_fastrtps_cpp SHARED
    ${PROJECT_SOURCE_DIR}/depends/rosidl_typesupport_fastrtps_cpp/mj_interfaces/msg/detail/dds_fastrtps/mjtype__type_support.cpp
    ${PROJECT_SOURCE_DIR}/depends/rosidl_typesupport_fastrtps_cpp/mj_interfaces/msg/detail/dds_fastrtps/mjtypeunder__type_support.cpp
)

target_include_directories(mj_interfaces__rosidl_typesupport_fastrtps_cpp PUBLIC
    ${PROJECT_SOURCE_DIR}/../../dal_msg/include/rosidl
    ${PROJECT_SOURCE_DIR}/../../dal_msg/include/rosidl/rosidl_runtime_c
    ${PROJECT_SOURCE_DIR}/../../dal_msg/include/rosidl/rosidl_runtime_cpp
    ${PROJECT_SOURCE_DIR}/../../dal_msg/include/rosidl_typesupport_fastrtps
    ${PROJECT_SOURCE_DIR}/../../dal_msg/include/rosidl_typesupport_interface
    ${PROJECT_SOURCE_DIR}/depends/rosidl_generator_cpp
    ${PROJECT_SOURCE_DIR}/depends/rosidl_typesupport_fastrtps_cpp
)

add_library(mj_interfaces__rosidl_typesupport_introspection_cpp SHARED
    ${PROJECT_SOURCE_DIR}/depends/rosidl_typesupport_introspection_cpp/mj_interfaces/msg/detail/mjtype__type_support.cpp
    ${PROJECT_SOURCE_DIR}/depends/rosidl_typesupport_introspection_cpp/mj_interfaces/msg/detail/mjtypeunder__type_support.cpp
)

target_include_directories(mj_interfaces__rosidl_typesupport_introspection_cpp PUBLIC
    ${PROJECT_SOURCE_DIR}/../../dal_msg/include/rosidl
    ${PROJECT_SOURCE_DIR}/../../dal_msg/include/rosidl/rosidl_runtime_c
    ${PROJECT_SOURCE_DIR}/../../dal_msg/include/rosidl/rosidl_runtime_cpp
    ${PROJECT_SOURCE_DIR}/../../dal_msg/include/rosidl_typesupport_interface
    ${PROJECT_SOURCE_DIR}/../../dal_msg/include/rosidl_typesupport_introspection
    ${PROJECT_SOURCE_DIR}/depends/rosidl_generator_cpp
    ${PROJECT_SOURCE_DIR}/depends/rosidl_typesupport_introspection_cpp
)

add_executable(fastdds_pubsub
    fastdds_app/fastdds_pubsub.cpp
)

target_include_directories(fastdds_pubsub PUBLIC
    ${PROJECT_SOURCE_DIR}/depends/rosidl_generator_cpp)

target_link_libraries(fastdds_pubsub 
    dal_typesupport_fastdds_depends
    mj_interfaces__rosidl_typesupport_cpp
    fastrtps
    fastcdr)

# cyclonedds
add_executable(cyclonedds_pubsub
    ${PROJECT_SOURCE_DIR}/cyclonedds_app/cyclonedds_pubsub.cpp
)

target_link_libraries(cyclonedds_pubsub
    dal_typesupport_cyclonedds_depends
    mj_interfaces__rosidl_typesupport_cpp
    ddsc
    dl)

add_executable(cyclonedds_pub
    ${PROJECT_SOURCE_DIR}/cyclonedds_app/cyclonedds_pub.cpp
)

target_link_libraries(cyclonedds_pub
    dal_typesupport_cyclonedds_depends
    mj_interfaces__rosidl_typesupport_cpp
    ddsc
    dl)

add_executable(cyclonedds_sub
    ${PROJECT_SOURCE_DIR}/cyclonedds_app/cyclonedds_sub.cpp
)

target_link_libraries(cyclonedds_sub
    dal_typesupport_cyclonedds_depends
    mj_interfaces__rosidl_typesupport_cpp
    ddsc
    dl)

# rticonnextdds
if(${BUILD_RTIDDS})
if(CMAKE_EXTRA_SYSTEM MATCHES QNX)
    add_definitions(-DRTI_QNX)
else()
    add_definitions(-DRTI_UNIX)
endif()

add_executable(rticonnextdds_pubsub
    ${PROJECT_SOURCE_DIR}/rticonnextdds_app/rticonnextdds_pubsub.cpp
)

target_link_libraries(rticonnextdds_pubsub
    dal_typesupport_rticonnextdds_depends
    mj_interfaces__rosidl_typesupport_cpp
    fastcdr)
endif()