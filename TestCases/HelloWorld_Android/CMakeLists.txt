cmake_minimum_required(VERSION 3.5)

project(HelloWorld_Android)

add_executable(dal_android_testcase_talker
    test_talker.cc
)
add_executable(dal_android_testcase_listener
    test_listener.cc
)

target_link_libraries(dal_android_testcase_talker dal )
target_link_libraries(dal_android_testcase_listener dal )

message(warning ${PROJECT_SOURCE_DIR}/dalidl_generator_cpp)

target_include_directories(dal_android_testcase_talker PUBLIC 
    ${PROJECT_SOURCE_DIR}/dalidl_generator_cpp
    ${PROJECT_SOURCE_DIR}/../../dal_msg/include/dcutils
    ${PROJECT_SOURCE_DIR}/../../dal_msg/include/dcpputils
    ${PROJECT_SOURCE_DIR}/../../dal_msg/include/dalidl
    ${PROJECT_SOURCE_DIR}/../../dal_msg/include/dalidl/dalidl_runtime_c
    ${PROJECT_SOURCE_DIR}/../../dal_msg/include/dalidl/dalidl_runtime_cpp
    ${PROJECT_SOURCE_DIR}/../../dal_msg/include/dalidl_typesupport
    ${PROJECT_SOURCE_DIR}/../../dal_msg/include/dalidl_typesupport_interface
    ${PROJECT_SOURCE_DIR}/../../dal_msg/include/dalidl_typesupport_fastrtps
    ${PROJECT_SOURCE_DIR}/../../dal_msg/include/dalidl_typesupport_introspection
    ${PROJECT_SOURCE_DIR}/../../dal_msg/include/dal
    ${PROJECT_SOURCE_DIR}/../../dal_msg/include/dal_fastrtps
    ${PROJECT_SOURCE_DIR}/../../dal_msg/include/dal_fastrtps/dal_fastrtps_cpp)
    
target_include_directories(dal_android_testcase_listener PUBLIC 
    ${PROJECT_SOURCE_DIR}/dalidl_generator_cpp
    ${PROJECT_SOURCE_DIR}/../../dal_msg/include/dcutils
    ${PROJECT_SOURCE_DIR}/../../dal_msg/include/dcpputils
    ${PROJECT_SOURCE_DIR}/../../dal_msg/include/dalidl
    ${PROJECT_SOURCE_DIR}/../../dal_msg/include/dalidl/dalidl_runtime_c
    ${PROJECT_SOURCE_DIR}/../../dal_msg/include/dalidl/dalidl_runtime_cpp
    ${PROJECT_SOURCE_DIR}/../../dal_msg/include/dalidl_typesupport
    ${PROJECT_SOURCE_DIR}/../../dal_msg/include/dalidl_typesupport_interface
    ${PROJECT_SOURCE_DIR}/../../dal_msg/include/dalidl_typesupport_fastrtps
    ${PROJECT_SOURCE_DIR}/../../dal_msg/include/dalidl_typesupport_introspection
    ${PROJECT_SOURCE_DIR}/../../dal_msg/include/dal
    ${PROJECT_SOURCE_DIR}/../../dal_msg/include/dal_fastrtps
    ${PROJECT_SOURCE_DIR}/../../dal_msg/include/dal_fastrtps/dal_fastrtps_cpp)

install(TARGETS
        dal_android_testcase_talker dal_android_testcase_listener
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}/dal/TestCases/HelloWorld_Android)
install(DIRECTORY ./conf/
        DESTINATION ${CMAKE_INSTALL_BINDIR}/dal/TestCases/HelloWorld_Android/conf)