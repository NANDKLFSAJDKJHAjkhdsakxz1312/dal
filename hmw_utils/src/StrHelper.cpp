#ifdef __cplusplus
extern "C" {
#endif

#include "hmw_utils/StrHelper.hpp"
#include "hmw/allocator.h"

char* hmw_strdup(const char* s)
{
    if (s == nullptr) {
        return nullptr;
    }

    size_t len = strlen(s) + 1;
    char* new_s = (char*)hmw_allocate(len);
    if (new_s == nullptr) {
        return nullptr;
    }

    return (char*)memcpy(new_s, s, len);
}

void hmw_strfree(char* s)
{
    if (s != nullptr) {
        hmw_free(s);
    }
}

#ifdef __cplusplus
}
#endif