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

#ifndef _DAL_DMABUFHEAP_DBH_NOTIFY_MSG_DEF_
#define _DAL_DMABUFHEAP_DBH_NOTIFY_MSG_DEF_

#include <string>
#include <unordered_set>

namespace dal_dmabufheap {

enum class DbhNotifyMsgDef {
    COMMON_DATA,
    RESIZE_INFO,
    DELETE_FDS
};

}  // namespace dal_dmabufheap

#endif  // _DAL_DMABUFHEAP_DBH_NOTIFY_MSG_DEF_