#ifdef __cplusplus
extern "C" {
#endif

#include "dal_utils/StrHelper.hpp"
#include "dal/allocator.h"

char* dal_strdup(const char* s)
{
    if (s == nullptr) {
        return nullptr;
    }

    size_t len = strlen(s) + 1;
    char* new_s = (char*)dal_allocate(len);
    if (new_s == nullptr) {
        return nullptr;
    }

    return (char*)memcpy(new_s, s, len);
}

void dal_strfree(char* s)
{
    if (s != nullptr) {
        dal_free(s);
    }
}

#ifdef __cplusplus
}
#endif