// Copyright 2018 Open Source Robotics Foundation, Inc.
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

#include "dcutils/error_handling.h"
#include "dcutils/types/uint8_array.h"

dcutils_uint8_array_t
dcutils_get_zero_initialized_uint8_array(void)
{
  static dcutils_uint8_array_t uint8_array = {
    .buffer = NULL,
    .buffer_length = 0lu,
    .buffer_capacity = 0lu
  };
  uint8_array.allocator = dcutils_get_zero_initialized_allocator();
  return uint8_array;
}

dcutils_ret_t
dcutils_uint8_array_init(
  dcutils_uint8_array_t * uint8_array,
  size_t buffer_capacity,
  const dcutils_allocator_t * allocator)
{
  DCUTILS_CHECK_ARGUMENT_FOR_NULL(uint8_array, DCUTILS_RET_INVALID_ARGUMENT);
  DCUTILS_CHECK_ALLOCATOR(allocator, return DCUTILS_RET_INVALID_ARGUMENT);

  uint8_array->buffer_length = 0lu;
  uint8_array->buffer_capacity = buffer_capacity;
  uint8_array->allocator = *allocator;

  if (buffer_capacity > 0lu) {
    uint8_array->buffer = (uint8_t *)allocator->allocate(
      buffer_capacity * sizeof(uint8_t), allocator->state);
    DCUTILS_CHECK_FOR_NULL_WITH_MSG(
      uint8_array->buffer,
      "failed to allocate memory for uint8 array",
      uint8_array->buffer_capacity = 0lu;
      uint8_array->buffer_length = 0lu;
      return DCUTILS_RET_BAD_ALLOC);
  }

  return DCUTILS_RET_OK;
}

dcutils_ret_t
dcutils_uint8_array_fini(dcutils_uint8_array_t * uint8_array)
{
  DCUTILS_CHECK_ARGUMENT_FOR_NULL(uint8_array, DCUTILS_RET_INVALID_ARGUMENT);

  dcutils_allocator_t * allocator = &uint8_array->allocator;
  DCUTILS_CHECK_ALLOCATOR(allocator, return DCUTILS_RET_INVALID_ARGUMENT);

  allocator->deallocate(uint8_array->buffer, allocator->state);
  uint8_array->buffer = NULL;
  uint8_array->buffer_length = 0lu;
  uint8_array->buffer_capacity = 0lu;

  return DCUTILS_RET_OK;
}

dcutils_ret_t
dcutils_uint8_array_resize(dcutils_uint8_array_t * uint8_array, size_t new_size)
{
  DCUTILS_CHECK_ARGUMENT_FOR_NULL(uint8_array, DCUTILS_RET_INVALID_ARGUMENT);

  if (0lu == new_size) {
    DCUTILS_SET_ERROR_MSG("new size of uint8_array has to be greater than zero");
    return DCUTILS_RET_INVALID_ARGUMENT;
  }

  dcutils_allocator_t * allocator = &uint8_array->allocator;
  DCUTILS_CHECK_ALLOCATOR(allocator, return DCUTILS_RET_INVALID_ARGUMENT);

  if (new_size == uint8_array->buffer_capacity) {
    // nothing to do here
    return DCUTILS_RET_OK;
  }

  uint8_array->buffer = dcutils_reallocf(
    uint8_array->buffer, new_size * sizeof(uint8_t), allocator);
  DCUTILS_CHECK_FOR_NULL_WITH_MSG(
    uint8_array->buffer,
    "failed to reallocate memory for uint8 array",
    uint8_array->buffer_capacity = 0lu;
    uint8_array->buffer_length = 0lu;
    return DCUTILS_RET_BAD_ALLOC);

  uint8_array->buffer_capacity = new_size;
  if (new_size < uint8_array->buffer_length) {
    uint8_array->buffer_length = new_size;
  }

  return DCUTILS_RET_OK;
}
