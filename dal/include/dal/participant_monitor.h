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

#ifndef _DAL_PARTICIPANT_MONITOR_H_
#define _DAL_PARTICIPANT_MONITOR_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "dal/guid.h"
#include "dal/dal_string.h"

typedef enum dal_participant_status_e
{
    DAL_PARTICIPANT_ONLINE = 0,
    DAL_PARTICIPANT_OFFLINE_NORMALLY = 1,
    DAL_PARTICIPANT_OFFLINE_ABNORMALLY = 2,
} dal_participant_status_t;

typedef struct dal_participant_monitor_info_s
{
    dal_participant_status_t status;
    dal_guid_t guid;
    dal_string_t participant_name;

} dal_participant_monitor_info_t;

typedef void (*dal_participant_monitor_callback)(dal_participant_monitor_info_t*, void*);

#ifdef __cplusplus
}
#endif

#endif  // _DAL_PARTICIPANT_MONITOR_H_
