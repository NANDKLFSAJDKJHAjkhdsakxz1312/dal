@# Included from dalidl_typesupport_introspection_cpp/resource/idl__dalidl_typesupport_introspection_cpp.hpp.em
@{
TEMPLATE(
    'msg__dalidl_typesupport_introspection_cpp.hpp.em',
    package_name=package_name, interface_path=interface_path, message=service.request_message,
    include_directives=include_directives)
}@

@{
TEMPLATE(
    'msg__dalidl_typesupport_introspection_cpp.hpp.em',
    package_name=package_name, interface_path=interface_path, message=service.response_message,
    include_directives=include_directives)
}@

@{
TEMPLATE(
    'msg__dalidl_typesupport_introspection_cpp.hpp.em',
    package_name=package_name, interface_path=interface_path, message=service.event_message,
    include_directives=include_directives)
}@

@{
header_files = [
    'dal_msg/dalidl_runtime_c/service_type_support_struct.h',
    'dalidl_typesupport_interface/macros.h',
    'dalidl_typesupport_introspection_cpp/visibility_control.h',
]
}@
@[for header_file in header_files]@
@[    if header_file in include_directives]@
// already included above
// @
@[    else]@
@{include_directives.add(header_file)}@
@[    end if]@
#include "@(header_file)"
@[end for]@

#ifdef __cplusplus
extern "C"
{
#endif

DALIDL_TYPESUPPORT_INTROSPECTION_CPP_PUBLIC
const dalidl_service_type_support_t *
  DALIDL_TYPESUPPORT_INTERFACE__SERVICE_SYMBOL_NAME(dalidl_typesupport_introspection_cpp, @(', '.join([package_name] + list(interface_path.parents[0].parts))), @(service.namespaced_type.name))();

#ifdef __cplusplus
}
#endif
