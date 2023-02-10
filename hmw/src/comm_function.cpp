#include <dlfcn.h>
#include <stdlib.h>
#include <unistd.h>
#include <iostream>

#include "hmw/hmw.h"
#include "hmw/domain_participant.h"

inline std::string get_plugin_path() {
  const char* root_dir = getenv("PLUGIN_PATH");
  std::string path;
  if (root_dir == nullptr || std::string(root_dir).empty()) {
    path = "./libhmw_fastdds.so";
  } else {
    path = root_dir;
  }

  if (access(path.c_str(), F_OK) != -1) {
    return path;
  }

  std::cerr << "ERROR: hmw impl plugin path is invalid." << std::endl;
  exit(1);
}

static struct PluginHandle {
  void* handle_;
  PluginHandle() {
    handle_ = dlopen(get_plugin_path().c_str(), RTLD_NOW);
    if (handle_ == nullptr) {
      std::cerr << "ERROR: Unable to open plugin: " << dlerror() << std::endl;
      exit(1);
    }
  }

  ~PluginHandle() { dlclose(handle_); }
} plugin_handle;

#define COMM_FUNCTION_ARG_0(func, return_type)                           \
 return_type func() {                                                    \
   static void* func_handle = dlsym(plugin_handle.handle_, #func);       \
   if (func_handle == nullptr) {                                         \
     std::cerr << "ERROR: Unable to find symbol '" << #func              \
               << "': " << dlerror() << std::endl;                       \
     exit(1);                                                            \
   }                                                                     \
   return reinterpret_cast<return_type (*)()>(func_handle)(); \
}

#define COMM_FUNCTION_ARG_1(func, type, return_type)                     \
 return_type func(type arg) {                                            \
   static void* func_handle = dlsym(plugin_handle.handle_, #func);       \
   if (func_handle == nullptr) {                                         \
     std::cerr << "ERROR: Unable to find symbol '" << #func              \
               << "': " << dlerror() << std::endl;                       \
     exit(1);                                                            \
   }                                                                     \
   return reinterpret_cast<return_type (*)(type)>(func_handle)(arg); \
}

#define COMM_FUNCTION_ARG_2(func, type1, type2, return_type)             \
 return_type func(type1 arg1, type2 arg2) {                              \
   static void* func_handle = dlsym(plugin_handle.handle_, #func);       \
   if (func_handle == nullptr) {                                         \
     std::cerr << "ERROR: Unable to find symbol '" << #func              \
               << "': " << dlerror() << std::endl;                       \
     exit(1);                                                            \
   }                                                                     \
   return reinterpret_cast<return_type (*)(type1, type2)>                \
     (func_handle)(arg1, arg2);                                          \
}

#define COMM_FUNCTION_ARG_3(func, type1, type2, type3, return_type)      \
 return_type func(type1 arg1, type2 arg2, type3 arg3) {                  \
   static void* func_handle = dlsym(plugin_handle.handle_, #func);       \
   if (func_handle == nullptr) {                                         \
     std::cerr << "ERROR: Unable to find symbol '" << #func              \
               << "': " << dlerror() << std::endl;                       \
     exit(1);                                                            \
   }                                                                     \
   return reinterpret_cast<return_type (*)(type1, type2, type3)>         \
     (func_handle)(arg1, arg2, arg3);                                    \
}

#define COMM_FUNCTION_ARG_4(func, type1, type2, type3, type4, return_type)\
 return_type func(type1 arg1, type2 arg2, type3 arg3, type4 arg4) {      \
   static void* func_handle = dlsym(plugin_handle.handle_, #func);       \
   if (func_handle == nullptr) {                                         \
     std::cerr << "ERROR: Unable to find symbol '" << #func              \
               << "': " << dlerror() << std::endl;                       \
     exit(1);                                                            \
   }                                                                     \
   return reinterpret_cast<return_type (*)(type1, type2, type3, type4)>  \
     (func_handle)(arg1, arg2, arg3, arg4);                              \
}

#ifdef __cplusplus
extern "C"
{
#endif

//for test
COMM_FUNCTION_ARG_0(hmw_1, void)
COMM_FUNCTION_ARG_1(hmw_2, int, int)
COMM_FUNCTION_ARG_1(hmw_3, struct hmw_ds *, void)
COMM_FUNCTION_ARG_2(hmw_4, int, int, void)

// API definition
COMM_FUNCTION_ARG_4(hmw_create_domain_participant,
  DomainId_t,
  DomainParticipantQos *,
  hmw_domain_participant_listener_t *,
  StatusMask,
  hmw_domain_participant_t *)

COMM_FUNCTION_ARG_1(hmw_delete_domain_participant,
  hmw_domain_participant_t *,
  ReturnCode_t)

#ifdef __cplusplus
}
#endif