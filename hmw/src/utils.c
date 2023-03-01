/*
  © 2022 BLACK SESAME TECHNOLOGIES
 All rights reserved.
 (This product is licensed to: [Hanhai-ADSP Autonomous Driving Solution
 Platform] This computer software is protected by copyright law and
 international treaties. Use, reproduction, or distribution of this software is
 subject to the license agreement between you and Black Sesame Technologies.
 Unauthorized reproduction or distribution of this program, or any portion of
 it, may result in severe civil and criminal penalties and will be prosecuted to
 the maximum extent possible under the law.
*/

#include <stdlib.h>

#include "hmw/utils.h"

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

static void* _default_zero_allocate(size_t number_of_elements,
                                    size_t size_of_element)
{
    return calloc(number_of_elements, size_of_element);
}

hmw_utils_allocator_t hmw_utils_get_allocator()
{
    static hmw_utils_allocator_t default_allocator = {
        .allocate = _default_allocate,
        .deallocate = _default_deallocate,
        .reallocate = _default_reallocate,
        .zero_allocate = _default_zero_allocate,
    };
    return default_allocator;
}