cmake_minimum_required(VERSION 3.5)

project(demo_lib)

set(DEMO_LIB_FILES
    ${PROJECT_SOURCE_DIR}/libmj_interfaces__rosidl_typesupport_cpp.so
    ${PROJECT_SOURCE_DIR}/libmj_interfaces__rosidl_typesupport_fastrtps_cpp.so
    ${PROJECT_SOURCE_DIR}/libmj_interfaces__rosidl_typesupport_introspection_cpp.so
    ${PROJECT_SOURCE_DIR}/libmy_package__rosidl_typesupport_cpp.so
    ${PROJECT_SOURCE_DIR}/libmy_package__rosidl_typesupport_fastrtps_cpp.so
    ${PROJECT_SOURCE_DIR}/libmy_package__rosidl_typesupport_introspection_cpp.so)

install(FILES ${DEMO_LIB_FILES}
        DESTINATION ${CMAKE_INSTALL_LIBDIR})