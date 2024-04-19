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

#ifndef _DAL_ERROR_HANDLING_H_
#define _DAL_ERROR_HANDLING_H_

#ifdef __cplusplus
extern "C" {
#endif

#define DAL_CHECK_ARGUMENT_FOR_NULL(arg, ret)                                                      \
    DAL_CHECK_FOR_NULL_WITH_MSG(arg, #arg "argument is null", return ret)

#define DAL_CHECK_FOR_NULL_WITH_MSG(value, msg, proc)                                              \
    do {                                                                                           \
        if (NULL == value) {                                                                       \
            DAL_SET_ERROR_MSG(msg);                                                                \
            proc;                                                                                  \
        }                                                                                          \
    } while (0)

#define DAL_SET_ERROR_MSG(msg)

#ifdef __cplusplus
}
#endif

#endif  // _DAL_ERROR_HANDLING_H_