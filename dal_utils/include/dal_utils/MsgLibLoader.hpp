/*
 * Copyright (c) 2024 Black Sesame Technologies
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef DAL_UTILS_MSG_LIB_LOADER_HPP
#define DAL_UTILS_MSG_LIB_LOADER_HPP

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

#endif  // DAL_UTILS_MSG_LIB_LOADER_HPP