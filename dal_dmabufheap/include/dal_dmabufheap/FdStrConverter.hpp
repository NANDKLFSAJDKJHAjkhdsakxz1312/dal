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

#ifndef _DAL_DMABUFHEAP_FD_STR_CONVERTER_
#define _DAL_DMABUFHEAP_FD_STR_CONVERTER_

#include <string>
#include <vector>
#include <sstream>

namespace dal_dmabufheap {

bool Fds2Str(const std::vector<int32_t>& fds, std::string& result);
bool Str2Fds(const std::string& str, std::vector<int32_t>& fds);

}  // namespace dal_dmabufheap

#endif  // _DAL_DMABUFHEAP_FD_STR_CONVERTER_