#include <dlfcn.h>
#include <stdlib.h>
#include <unistd.h>
#include <iostream>

#include "dds/dds.h"
#include "dds/types.h"

inline std::string get_plugin_path() {
  const char* root_dir = getenv("PLUGIN_PATH");
  std::string path;
  if (root_dir == nullptr || std::string(root_dir).empty()) {
    path = "./libdds_fastdds.so";
  } else {
    path = root_dir;
  }

  if (access(path.c_str(), F_OK) != -1) {
    return path;
  }

  std::cerr << "ERROR: DDS impl plugin path is invalid." << std::endl;
  exit(1);
}

static struct PluginHandle {
  void* handle_;
  PluginHandle() {
    handle_ = dlopen(get_plugin_path().c_str(), RTLD_LAZY);
    if (handle_ == nullptr) {
      std::cerr << "ERROR: Unable to open plugin: " << dlerror() << std::endl;
      exit(1);
    }
  }

  ~PluginHandle() { dlclose(handle_); }
} plugin_handle;

#define COMM_FUNCTION_ARG_2(func, type1, type2, return_type)             \
 return_type func(type1 arg1, type2 arg2) {                              \
   static void* func_handle = dlsym(plugin_handle.handle_, #func);       \
   if (func_handle == nullptr) {                                         \
     std::cerr << "ERROR: Unable to find symbol '" << #func              \
               << "': " << dlerror() << std::endl;                       \
     exit(1);                                                            \
   }                                                                     \
   return reinterpret_cast<return_type (*)(type1, type2)>(func_handle)(arg1, \
                                                                  arg2); \
}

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

COMM_FUNCTION_ARG_0(dds_1, void)
COMM_FUNCTION_ARG_1(dds_2, int, int)
COMM_FUNCTION_ARG_1(dds_3, struct dds_ds *, void)
COMM_FUNCTION_ARG_2(dds_4, int, int, void)