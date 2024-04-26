// Copyright 2015 Open Source Robotics Foundation, Inc.
//
// Copyleft 2024, Black Sesame Technologies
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

#ifndef DAL__MACROS_H_
#define DAL__MACROS_H_

#include "dcutils/macros.h"

/// Expand the argument to its literal text
#define DAL_STRINGIFY(x) DCUTILS_STRINGIFY(x)

/// Indicate that a variable is not used, and prevent compiler from issuing warnings
#define DAL_WARN_UNUSED DCUTILS_WARN_UNUSED

#endif  // DAL__MACROS_H_
