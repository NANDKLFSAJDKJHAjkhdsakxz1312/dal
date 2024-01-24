/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#ifndef _DAL_CONFIG_LOADER_H_
#define _DAL_CONFIG_LOADER_H_

#include "dal/ret_type.h"

#ifdef __cplusplus
extern "C" {
#endif

#define DAL_CONFIG_FILE_PATH_ENV "DAL_CONFIG_PATH"

dal_ret_t dal_load_config_from_path(const char* path, void* config);

#ifdef __cplusplus
}
#endif

#endif  // _DAL_CONFIG_LOADER_H_