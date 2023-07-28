#!/usr/bin/env python3

import sys

from rosidl_generator_cpp import generate_cpp_from_dict as rosidl_generator_cpp_gen
from rosidl_typesupport_cpp import generate_cpp_from_dict as rosidl_typesupport_cpp_gen
from rosidl_typesupport_fastrtps_cpp import generate_cpp_from_dict as rosidl_typesupport_fastrtps_cpp_gen
from rosidl_typesupport_introspection_cpp import generate_cpp_from_dict as rosidl_typesupport_introspection_cpp_gen

from path_helper import update_path
from path_helper import check_directory

arg_typesupports = ['rosidl_typesupport_fastrtps_cpp', 'rosidl_typesupport_introspection_cpp']

rosidl_generator_cpp_arg_dict = {
	"package_name": "${PKG_NAME}",
	"output_dir": "${CURRENT_DIR}/build/${PKG_NAME}/rosidl_generator_cpp/${PKG_NAME}",
	"template_dir": "${CURRENT_DIR}/resource/rosidl_generator_cpp",
	"idl_tuples": [],
	"target_dependencies": [
		"${CURRENT_DIR}/resource/rosidl_generator_cpp/action__builder.hpp.em",
		"${CURRENT_DIR}/resource/rosidl_generator_cpp/action__struct.hpp.em",
		"${CURRENT_DIR}/resource/rosidl_generator_cpp/action__traits.hpp.em",
		"${CURRENT_DIR}/resource/rosidl_generator_cpp/idl.hpp.em",
		"${CURRENT_DIR}/resource/rosidl_generator_cpp/idl__builder.hpp.em",
		"${CURRENT_DIR}/resource/rosidl_generator_cpp/idl__struct.hpp.em",
		"${CURRENT_DIR}/resource/rosidl_generator_cpp/idl__traits.hpp.em",
		"${CURRENT_DIR}/resource/rosidl_generator_cpp/msg__builder.hpp.em",
		"${CURRENT_DIR}/resource/rosidl_generator_cpp/msg__struct.hpp.em",
		"${CURRENT_DIR}/resource/rosidl_generator_cpp/msg__traits.hpp.em",
		"${CURRENT_DIR}/resource/rosidl_generator_cpp/srv__builder.hpp.em",
		"${CURRENT_DIR}/resource/rosidl_generator_cpp/srv__struct.hpp.em",
		"${CURRENT_DIR}/resource/rosidl_generator_cpp/srv__traits.hpp.em",
	]
}

rosidl_typesupport_cpp_arg_dict = {
    "package_name": "${PKG_NAME}",
    "output_dir": "${CURRENT_DIR}/build/${PKG_NAME}/rosidl_typesupport_cpp/${PKG_NAME}",
    "template_dir": "${CURRENT_DIR}/resource/rosidl_typesupport_cpp",
    "idl_tuples": [],
    "target_dependencies": [
        "${CURRENT_DIR}/resource/rosidl_typesupport_cpp/action__type_support.cpp.em",
        "${CURRENT_DIR}/resource/rosidl_typesupport_cpp/idl__type_support.cpp.em",
        "${CURRENT_DIR}/resource/rosidl_typesupport_cpp/msg__type_support.cpp.em",
        "${CURRENT_DIR}/resource/rosidl_typesupport_cpp/srv__type_support.cpp.em",
    ]
}

rosidl_typesupport_fastrtps_cpp_arg_dict = {
    "package_name": "${PKG_NAME}",
    "output_dir": "${CURRENT_DIR}/build/${PKG_NAME}/rosidl_typesupport_fastrtps_cpp/${PKG_NAME}",
    "template_dir": "${CURRENT_DIR}/resource/rosidl_typesupport_fastrtps_cpp",
    "idl_tuples": [],
    "target_dependencies": [
        "${CURRENT_DIR}/resource/rosidl_typesupport_fastrtps_cpp/idl__rosidl_typesupport_fastrtps_cpp.hpp.em",
        "${CURRENT_DIR}/resource/rosidl_typesupport_fastrtps_cpp/idl__type_support.cpp.em",
        "${CURRENT_DIR}/resource/rosidl_typesupport_fastrtps_cpp/msg__rosidl_typesupport_fastrtps_cpp.hpp.em",
        "${CURRENT_DIR}/resource/rosidl_typesupport_fastrtps_cpp/msg__type_support.cpp.em",
        "${CURRENT_DIR}/resource/rosidl_typesupport_fastrtps_cpp/srv__rosidl_typesupport_fastrtps_cpp.hpp.em",
        "${CURRENT_DIR}/resource/rosidl_typesupport_fastrtps_cpp/srv__type_support.cpp.em",
    ]
}

rosidl_typesupport_introspection_cpp_arg_dict = {
    "package_name": "${PKG_NAME}",
    "output_dir": "${CURRENT_DIR}/build/${PKG_NAME}/rosidl_typesupport_introspection_cpp/${PKG_NAME}",
    "template_dir": "${CURRENT_DIR}/resource/rosidl_typesupport_introspection_cpp",
    "idl_tuples": [],
    "target_dependencies": [
        "${CURRENT_DIR}/resource/rosidl_typesupport_introspection_cpp/idl__rosidl_typesupport_introspection_cpp.hpp.em",
        "${CURRENT_DIR}/resource/rosidl_typesupport_introspection_cpp/idl__type_support.cpp.em",
        "${CURRENT_DIR}/resource/rosidl_typesupport_introspection_cpp/msg__rosidl_typesupport_introspection_cpp.hpp.em",
        "${CURRENT_DIR}/resource/rosidl_typesupport_introspection_cpp/msg__type_support.cpp.em",
        "${CURRENT_DIR}/resource/rosidl_typesupport_introspection_cpp/srv__rosidl_typesupport_introspection_cpp.hpp.em",
        "${CURRENT_DIR}/resource/rosidl_typesupport_introspection_cpp/srv__type_support.cpp.em",
    ]
}

def code_gen(path):
    """
    use rosidl to generate msg type class files and typesupport files.

    Args:
        path: the path of a package, there must exist .idl file(s) in '${path}/msg'
    Returns:
        1: error occurs in code generating process.
        0: code generating succeed.
    Example:
        'python3 code_gen.py ~/my_interfaces'

        If you have the following directory structure:
        mj_interfaces
        └── msg
            ├── MsgA.idl
            └── MsgB.idl

    """
    success, pkg_name, pkg_parent_dir, idl_filenames = check_directory(path)
    if success:
        print("package name is: ", pkg_name)
    else:
        print("Error! no .idl file exist in msg directory.")
        return 1

    update_path(rosidl_generator_cpp_arg_dict, pkg_name, pkg_parent_dir, idl_filenames)
    update_path(rosidl_typesupport_cpp_arg_dict, pkg_name, pkg_parent_dir, idl_filenames)
    update_path(rosidl_typesupport_fastrtps_cpp_arg_dict, pkg_name, pkg_parent_dir, idl_filenames)
    update_path(rosidl_typesupport_introspection_cpp_arg_dict, pkg_name, pkg_parent_dir, idl_filenames)

    # import json
    # formatted_dict = json.dumps(rosidl_typesupport_cpp_arg_dict, indent=4)
    # print(formatted_dict)

    gen_files_generator = rosidl_generator_cpp_gen(rosidl_generator_cpp_arg_dict)
    if len(gen_files_generator) != 0:
        print("[rosidl_generator_cpp] generate code succeed.", )
    else:
        print("[rosidl_generator_cpp] generate code failed!" , end='\n', file=sys.stderr, flush=True)
        return 1

    gen_files_typesupport = rosidl_typesupport_cpp_gen(rosidl_typesupport_cpp_arg_dict, arg_typesupports)
    if len(gen_files_typesupport) != 0:
        print("[rosidl_typesupport_cpp] generate code succeed.")
    else:
        print("[rosidl_typesupport_cpp] generate code failed!" , end='\n', file=sys.stderr, flush=True)
        return 1
    
    gen_files_fastrtps = rosidl_typesupport_fastrtps_cpp_gen(rosidl_typesupport_fastrtps_cpp_arg_dict)
    if len(gen_files_fastrtps) != 0:
        print("[rosidl_typesupport_fastrtps_cpp] generate code succeed.")
    else:
        print("[rosidl_typesupport_fastrtps_cpp] generate code failed!" , end='\n', file=sys.stderr, flush=True)
        return 1


    gen_files_introspection = rosidl_typesupport_introspection_cpp_gen(rosidl_typesupport_introspection_cpp_arg_dict)
    if len(gen_files_introspection) != 0:
        print("[rosidl_typesupport_introspection_cpp] generate code succeed.")
    else:
        print("[rosidl_typesupport_introspection_cpp] generate code failed!" , end='\n', file=sys.stderr, flush=True)
        return 1

    return 0
    
    


