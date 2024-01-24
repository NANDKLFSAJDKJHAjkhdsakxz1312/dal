/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#ifdef __cplusplus
extern "C" {
#endif

#include "stdlib.h"
#include "string.h"
#include "dal_utils/StrHelper.hpp"

char* dal_strdup(const char* s)
{
    if (s == nullptr) {
        return nullptr;
    }

    size_t len = strlen(s) + 1;
    char* new_s = (char*)malloc(len);
    if (new_s == nullptr) {
        return nullptr;
    }

    return (char*)memcpy(new_s, s, len);
}

void dal_strfree(char* s)
{
    if (s != nullptr) {
        free(s);
    }
}

#ifdef __cplusplus
}
#endif