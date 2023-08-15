cmake_minimum_required(VERSION 3.5)

project(demo_lib)

set(DEMO_LIB_FILES
    libmj_interfaces__rosidl_typesupport_cpp.so
    libmj_interfaces__rosidl_typesupport_fastrtps_cpp.so
    libmj_interfaces__rosidl_typesupport_introspection_cpp.so
    libmy_package__rosidl_typesupport_cpp.so
    libmy_package__rosidl_typesupport_fastrtps_cpp.so
    libmy_package__rosidl_typesupport_introspection_cpp.so)

install(FILES ${DEMO_LIB_FILES}
        DESTINATION ${CMAKE_INSTALL_LIBDIR})