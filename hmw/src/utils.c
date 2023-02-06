#include <stdlib.h>

#include "hmw/utils.h"
#include "hmw/allocators.h"

static void * _default_allocate(size_t size)
{
    return malloc(size);
}

static void _default_deallocate(void * pointer)
{
    free(pointer);
}

static void * _default_reallocate(void * pointer, size_t size)
{
    return realloc(pointer, size);
}

static void *
_default_zero_allocate(size_t number_of_elements, size_t size_of_element)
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