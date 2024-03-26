/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#include <stdlib.h>
#include "dal/utils.h"

static void* _default_allocate(size_t size)
{
    return malloc(size);
}

static void _default_deallocate(void* pointer)
{
    free(pointer);
}

static void* _default_reallocate(void* pointer, size_t size)
{
    return realloc(pointer, size);
}

static void* _default_zero_allocate(size_t number_of_elements, size_t size_of_element)
{
    return calloc(number_of_elements, size_of_element);
}

dal_utils_allocator_t dal_utils_get_allocator()
{
    static dal_utils_allocator_t default_allocator = {
        .allocate = _default_allocate,
        .deallocate = _default_deallocate,
        .reallocate = _default_reallocate,
        .zero_allocate = _default_zero_allocate,
    };
    return default_allocator;
}