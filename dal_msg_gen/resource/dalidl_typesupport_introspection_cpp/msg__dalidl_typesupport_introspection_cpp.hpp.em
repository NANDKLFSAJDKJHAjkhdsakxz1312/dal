@# Included from dalidl_typesupport_introspection_cpp/resource/idl__dalidl_typesupport_introspection_cpp.hpp.em
@{
header_files = [
    'dal_msg/dalidl_runtime_c/message_type_support_struct.h',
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

// TODO(dirk-thomas) these visibility macros should be message package specific
DALIDL_TYPESUPPORT_INTROSPECTION_CPP_PUBLIC
const dalidl_message_type_support_t *
  DALIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(dalidl_typesupport_introspection_cpp, @(', '.join([package_name] + list(interface_path.parents[0].parts))), @(message.structure.namespaced_type.name))();

#ifdef __cplusplus
}
#endif
