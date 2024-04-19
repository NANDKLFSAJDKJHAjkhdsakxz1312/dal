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

#ifndef DAL_UTILS__STRDUP_H_
#define DAL_UTILS__STRDUP_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <stddef.h>

char* dal_strdup(const char* s);
void dal_strfree(char* s);

#ifdef __cplusplus
}
#endif

#endif  // DAL_UTILS__STRDUP_H_
