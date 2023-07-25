#ifndef HMW_UTILS_MSG_LIB_LOADER_HPP
#define HMW_UTILS_MSG_LIB_LOADER_HPP

#include <iostream>
#include <unordered_map>
#include <dlfcn.h>

class MsgLibLoader
{
public:
    static bool loadLibrary(const std::string& input);
    static void* getFunction(const std::string& input);

private:
    static bool
    parseInput(const std::string& input, std::string& aa, std::string& bb, std::string& cc);

public:
    static std::unordered_map<std::string, void*> libraryMap_;
    static std::unordered_map<std::string, const void*> typeSupportMap_;
};

#endif  // HMW_UTILS_MSG_LIB_LOADER_HPP