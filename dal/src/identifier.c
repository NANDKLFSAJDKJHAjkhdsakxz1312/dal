/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#include "dal/identifier.h"

#ifdef __cplusplus
extern "C" {
#endif

const char* dal_dds_impls[3] = {
    DAL_FASTDDS_IDENTIFIER,
    DAL_CYCLONEDDS_IDENTIFIER,
    DAL_RTICONNEXTDDS_IDENTIFIER
};

#ifdef __cplusplus
}
#endif