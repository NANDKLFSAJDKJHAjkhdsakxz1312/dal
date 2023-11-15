// generated from
// dalidl_typesupport_fastrtps_cpp/resource/dalidl_typesupport_fastrtps_cpp__visibility_control.h.in
// generated code does not contain a copyright notice

#ifndef DAL_DDS_COMMON__MSG__DALIDL_TYPESUPPORT_FASTRTPS_CPP__VISIBILITY_CONTROL_H_
#define DAL_DDS_COMMON__MSG__DALIDL_TYPESUPPORT_FASTRTPS_CPP__VISIBILITY_CONTROL_H_

#if __cplusplus
extern "C"
{
#endif

// This logic was borrowed (then namespaced) from the examples on the gcc wiki:
//     https://gcc.gnu.org/wiki/Visibility

#if defined _WIN32 || defined __CYGWIN__
  #ifdef __GNUC__
    #define DALIDL_TYPESUPPORT_FASTRTPS_CPP_EXPORT_dal_dds_common __attribute__ ((dllexport))
    #define DALIDL_TYPESUPPORT_FASTRTPS_CPP_IMPORT_dal_dds_common __attribute__ ((dllimport))
  #else
    #define DALIDL_TYPESUPPORT_FASTRTPS_CPP_EXPORT_dal_dds_common __declspec(dllexport)
    #define DALIDL_TYPESUPPORT_FASTRTPS_CPP_IMPORT_dal_dds_common __declspec(dllimport)
  #endif
  #ifdef DALIDL_TYPESUPPORT_FASTRTPS_CPP_BUILDING_DLL_dal_dds_common
    #define DALIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_dal_dds_common DALIDL_TYPESUPPORT_FASTRTPS_CPP_EXPORT_dal_dds_common
  #else
    #define DALIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_dal_dds_common DALIDL_TYPESUPPORT_FASTRTPS_CPP_IMPORT_dal_dds_common
  #endif
#else
  #define DALIDL_TYPESUPPORT_FASTRTPS_CPP_EXPORT_dal_dds_common __attribute__ ((visibility("default")))
  #define DALIDL_TYPESUPPORT_FASTRTPS_CPP_IMPORT_dal_dds_common
  #if __GNUC__ >= 4
    #define DALIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_dal_dds_common __attribute__ ((visibility("default")))
  #else
    #define DALIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_dal_dds_common
  #endif
#endif

#if __cplusplus
}
#endif

#endif  // DAL_DDS_COMMON__MSG__DALIDL_TYPESUPPORT_FASTRTPS_CPP__VISIBILITY_CONTROL_H_
