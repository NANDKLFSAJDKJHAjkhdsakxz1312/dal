/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#ifndef _DAL_UTILS_H_
#define _DAL_UTILS_H_

#ifdef __cplusplus
extern "C" {
#endif

typedef struct dal_utils_allocator_s
{
    void* (*allocate)(size_t size);
    void (*deallocate)(void* pointer);
    void* (*reallocate)(void* pointer, size_t size);
    void* (*zero_allocate)(size_t number_of_elements, size_t size_of_element);
} dal_utils_allocator_t;

dal_utils_allocator_t dal_utils_get_allocator(void);

#ifdef __cplusplus
}
#endif

#endif  // _DAL_UTILS_H_
