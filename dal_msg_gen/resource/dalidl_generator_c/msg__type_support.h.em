@# Included from dalidl_generator_c/resource/idl__type_support.h.em
@{header_file = 'dalidl_runtime_c/message_type_support_struct.h'}@
@[if header_file in include_directives]@
// already included above
// @
@[else]@
@{include_directives.add(header_file)}@
@[end if]@
#include "@(header_file)"

// Forward declare the get type support functions for this type.
DALIDL_GENERATOR_C_PUBLIC_@(package_name)
const dalidl_message_type_support_t *
DALIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(
  dalidl_typesupport_c,
  @(',\n  '.join(message.structure.namespaced_type.namespaced_name()))
)();
