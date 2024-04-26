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

#ifndef _DAL_LOCALHOST_H_
#define _DAL_LOCALHOST_H_

#ifdef __cplusplus
extern "C" {
#endif

typedef enum dal_localhost_only_e
{
    DAL_LOCALHOST_ONLY_DEFAULT = 0,
    DAL_LOCALHOST_ONLY_ENABLED = 1,
    DAL_LOCALHOST_ONLY_DISABLED = 2,
} dal_localhost_only_t;

#ifdef __cplusplus
}
#endif

#endif  // _DAL_LOCALHOST_H_
