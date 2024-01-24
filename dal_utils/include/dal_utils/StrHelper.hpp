/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#ifndef DAL_UTILS__STRDUP_H_
#define DAL_UTILS__STRDUP_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <stddef.h>

char* dal_strdup(const char* s);
void dal_strfree(char* s);

#ifdef __cplusplus
}
#endif

#endif  // DAL_UTILS__STRDUP_H_
