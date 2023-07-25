cmake_minimum_required(VERSION 3.5)

project(HelloWorld)

add_executable(hmw_testcase_talker
    test_talker.cc
)
add_executable(hmw_testcase_listener
    test_listener.cc
)

target_link_libraries(hmw_testcase_talker hmw )
target_link_libraries(hmw_testcase_listener hmw )

message(warning ${PROJECT_SOURCE_DIR}/rosidl_generator_cpp)

target_include_directories(hmw_testcase_talker PUBLIC 
    ${PROJECT_SOURCE_DIR}/rosidl_generator_cpp
    ${PROJECT_SOURCE_DIR}/../../hmw_ros2/include/rcutils
    ${PROJECT_SOURCE_DIR}/../../hmw_ros2/include/rcpputils
    ${PROJECT_SOURCE_DIR}/../../hmw_ros2/include/rosidl
    ${PROJECT_SOURCE_DIR}/../../hmw_ros2/include/rosidl/rosidl_runtime_cpp
    ${PROJECT_SOURCE_DIR}/../../hmw_ros2/include/rosidl_typesupport
    ${PROJECT_SOURCE_DIR}/../../hmw_ros2/include/rosidl_typesupport_interface
    ${PROJECT_SOURCE_DIR}/../../hmw_ros2/include/rosidl_typesupport_fastrtps
    ${PROJECT_SOURCE_DIR}/../../hmw_ros2/include/rosidl_typesupport_introspection
    ${PROJECT_SOURCE_DIR}/../../hmw_ros2/include/rmw
    ${PROJECT_SOURCE_DIR}/../../hmw_ros2/include/rmw_fastrtps
    ${PROJECT_SOURCE_DIR}/../../hmw_ros2/include/rmw_fastrtps/rmw_fastrtps_cpp)
target_include_directories(hmw_testcase_listener PUBLIC 
    ${PROJECT_SOURCE_DIR}/rosidl_generator_cpp
    ${PROJECT_SOURCE_DIR}/../../hmw_ros2/include/rcutils
    ${PROJECT_SOURCE_DIR}/../../hmw_ros2/include/rcpputils
    ${PROJECT_SOURCE_DIR}/../../hmw_ros2/include/rosidl
    ${PROJECT_SOURCE_DIR}/../../hmw_ros2/include/rosidl/rosidl_runtime_cpp
    ${PROJECT_SOURCE_DIR}/../../hmw_ros2/include/rosidl_typesupport
    ${PROJECT_SOURCE_DIR}/../../hmw_ros2/include/rosidl_typesupport_interface
    ${PROJECT_SOURCE_DIR}/../../hmw_ros2/include/rosidl_typesupport_fastrtps
    ${PROJECT_SOURCE_DIR}/../../hmw_ros2/include/rosidl_typesupport_introspection
    ${PROJECT_SOURCE_DIR}/../../hmw_ros2/include/rmw
    ${PROJECT_SOURCE_DIR}/../../hmw_ros2/include/rmw_fastrtps
    ${PROJECT_SOURCE_DIR}/../../hmw_ros2/include/rmw_fastrtps/rmw_fastrtps_cpp)

install(TARGETS
        hmw_testcase_talker hmw_testcase_listener
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}/hmw/TestCases/Helloworld)
install(DIRECTORY ./conf/
        DESTINATION ${CMAKE_INSTALL_BINDIR}/hmw/TestCases/Helloworld/conf)