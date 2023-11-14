cmake_minimum_required(VERSION 3.5)

project(HelloWorld)

add_executable(dal_testcase_talker
    test_talker.cc
)
add_executable(dal_testcase_listener
    test_listener.cc
)
add_executable(dal_testcase_inner_proc_pubsub
    test_inner_proc_pubsub.cc
)

target_link_libraries(dal_testcase_talker dal )
target_link_libraries(dal_testcase_listener dal )
target_link_libraries(dal_testcase_inner_proc_pubsub dal )

message(warning ${PROJECT_SOURCE_DIR}/rosidl_generator_cpp)

target_include_directories(dal_testcase_talker PUBLIC 
    ${PROJECT_SOURCE_DIR}/rosidl_generator_cpp
    ${PROJECT_SOURCE_DIR}/../../dal_msg/include/rcutils
    ${PROJECT_SOURCE_DIR}/../../dal_msg/include/rcpputils
    ${PROJECT_SOURCE_DIR}/../../dal_msg/include/rosidl
    ${PROJECT_SOURCE_DIR}/../../dal_msg/include/rosidl/rosidl_runtime_c
    ${PROJECT_SOURCE_DIR}/../../dal_msg/include/rosidl/rosidl_runtime_cpp
    ${PROJECT_SOURCE_DIR}/../../dal_msg/include/rosidl_typesupport
    ${PROJECT_SOURCE_DIR}/../../dal_msg/include/rosidl_typesupport_interface
    ${PROJECT_SOURCE_DIR}/../../dal_msg/include/rosidl_typesupport_fastrtps
    ${PROJECT_SOURCE_DIR}/../../dal_msg/include/rosidl_typesupport_introspection
    ${PROJECT_SOURCE_DIR}/../../dal_msg/include/dal
    ${PROJECT_SOURCE_DIR}/../../dal_msg/include/dal_fastrtps
    ${PROJECT_SOURCE_DIR}/../../dal_msg/include/dal_fastrtps/dal_fastrtps_cpp)
    
target_include_directories(dal_testcase_listener PUBLIC 
    ${PROJECT_SOURCE_DIR}/rosidl_generator_cpp
    ${PROJECT_SOURCE_DIR}/../../dal_msg/include/rcutils
    ${PROJECT_SOURCE_DIR}/../../dal_msg/include/rcpputils
    ${PROJECT_SOURCE_DIR}/../../dal_msg/include/rosidl
    ${PROJECT_SOURCE_DIR}/../../dal_msg/include/rosidl/rosidl_runtime_c
    ${PROJECT_SOURCE_DIR}/../../dal_msg/include/rosidl/rosidl_runtime_cpp
    ${PROJECT_SOURCE_DIR}/../../dal_msg/include/rosidl_typesupport
    ${PROJECT_SOURCE_DIR}/../../dal_msg/include/rosidl_typesupport_interface
    ${PROJECT_SOURCE_DIR}/../../dal_msg/include/rosidl_typesupport_fastrtps
    ${PROJECT_SOURCE_DIR}/../../dal_msg/include/rosidl_typesupport_introspection
    ${PROJECT_SOURCE_DIR}/../../dal_msg/include/dal
    ${PROJECT_SOURCE_DIR}/../../dal_msg/include/dal_fastrtps
    ${PROJECT_SOURCE_DIR}/../../dal_msg/include/dal_fastrtps/dal_fastrtps_cpp)

target_include_directories(dal_testcase_inner_proc_pubsub PUBLIC
    ${PROJECT_SOURCE_DIR}/rosidl_generator_cpp
    ${PROJECT_SOURCE_DIR}/../../dal_msg/include/rcutils
    ${PROJECT_SOURCE_DIR}/../../dal_msg/include/rcpputils
    ${PROJECT_SOURCE_DIR}/../../dal_msg/include/rosidl
    ${PROJECT_SOURCE_DIR}/../../dal_msg/include/rosidl/rosidl_runtime_c
    ${PROJECT_SOURCE_DIR}/../../dal_msg/include/rosidl/rosidl_runtime_cpp
    ${PROJECT_SOURCE_DIR}/../../dal_msg/include/rosidl_typesupport
    ${PROJECT_SOURCE_DIR}/../../dal_msg/include/rosidl_typesupport_interface
    ${PROJECT_SOURCE_DIR}/../../dal_msg/include/rosidl_typesupport_fastrtps
    ${PROJECT_SOURCE_DIR}/../../dal_msg/include/rosidl_typesupport_introspection
    ${PROJECT_SOURCE_DIR}/../../dal_msg/include/dal
    ${PROJECT_SOURCE_DIR}/../../dal_msg/include/dal_fastrtps
    ${PROJECT_SOURCE_DIR}/../../dal_msg/include/dal_fastrtps/dal_fastrtps_cpp)

install(TARGETS
        dal_testcase_talker dal_testcase_listener dal_testcase_inner_proc_pubsub
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}/dal/TestCases/Helloworld)
install(DIRECTORY ./conf/
        DESTINATION ${CMAKE_INSTALL_BINDIR}/dal/TestCases/Helloworld/conf)