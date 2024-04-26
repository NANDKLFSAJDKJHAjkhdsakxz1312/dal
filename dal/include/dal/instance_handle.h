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

#ifndef _DAL_INSTANCE_HANDLE_H_
#define _DAL_INSTANCE_HANDLE_H_

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct dal_instance_handle_s
{
    uint32_t segment_0_;  // low
    uint32_t segment_1_;
    uint32_t segment_2_;
    uint32_t segment_3_;  // high
} dal_instance_handle_t;

#ifdef __cplusplus
}
#endif

#endif  // _DAL_INSTANCE_HANDLE_H_