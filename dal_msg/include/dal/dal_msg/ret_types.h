// Copyright 2014-2018 Open Source Robotics Foundation, Inc.
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

#ifndef DAL__RET_TYPES_H_
#define DAL__RET_TYPES_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdint.h>

/// Return code for dal functions
typedef int32_t dal_msg_ret_t;
/// The operation ran as expected
#define DAL_RET_OK 0
/// Generic error to indicate operation could not complete successfully
#define DAL_RET_ERROR 1
/// The operation was halted early because it exceeded its timeout critera
#define dal_msg_ret_tIMEOUT 2
/// The operation or event handling is not supported.
#define DAL_RET_UNSUPPORTED 3

/// Failed to allocate memory
#define DAL_RET_BAD_ALLOC 10
/// Argument to function was invalid
#define DAL_RET_INVALID_ARGUMENT 11
/// Incorrect dal implementation.
#define DAL_RET_INCORRECT_DAL_IMPLEMENTATION 12

// dal node specific ret codes in 2XX
/// Failed to find node name
// Using same return code than in rcl
#define DAL_RET_NODE_NAME_NON_EXISTENT 203

#ifdef __cplusplus
}
#endif

#endif  // DAL__RET_TYPES_H_
