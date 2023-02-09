#include <string.h>

#include "hmw/allocators.h"
#include "hmw/utils.h"
#include "hmw/types.h"

void * hmw_allocate(size_t size)
{
    hmw_utils_allocator_t allocator = hmw_utils_get_allocator();
    void * ptr = allocator.allocate(size);
    if (ptr) {
        memset(ptr, 0, size);
    }
    return ptr;
}

void rmw_free(void * ptr)
{
    hmw_utils_allocator_t allocator = hmw_utils_get_allocator();
    allocator.deallocate(ptr);
}
