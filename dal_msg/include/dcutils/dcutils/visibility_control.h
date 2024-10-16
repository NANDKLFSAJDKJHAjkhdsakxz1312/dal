// Copyright 2015 Open Source Robotics Foundation, Inc.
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

#ifndef DCUTILS__VISIBILITY_CONTROL_H_
#define DCUTILS__VISIBILITY_CONTROL_H_

#include "dcutils/visibility_control_macros.h"

#ifdef DCUTILS_BUILDING_DLL
# define DCUTILS_PUBLIC DCUTILS_EXPORT
#else
# define DCUTILS_PUBLIC DCUTILS_IMPORT
#endif  // !DCUTILS_BUILDING_DLL

#if defined(_MSC_VER) || defined(__CYGWIN__)
# define DCUTILS_PUBLIC_TYPE DCUTILS_PUBLIC
#else  // defined(_MSC_VER) || defined(__CYGWIN__)
# define DCUTILS_PUBLIC_TYPE
#endif  // !defined(_MSC_VER) && !defined(__CYGWIN__)

#endif  // DCUTILS__VISIBILITY_CONTROL_H_
