/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#ifndef _DAL_IDENTIFIER_H_
#define _DAL_IDENTIFIER_H_

#ifdef __cplusplus
extern "C" {
#endif

#define DAL_FASTDDS_IDENTIFIER "FASTDDS"
#define DAL_GREENSTONEDDS_IDENTIFIER "GREENSTONEDDS"
#define DAL_CYCLONEDDS_IDENTIFIER "CYCLONEDDS"
#define DAL_RTICONNEXTDDS_IDENTIFIER "RTICONNEXTDDS"

const char* dal_get_identifier();

extern const char* dal_dds_impls[3];

#ifdef __cplusplus
}
#endif

#endif  // _DAL_IDENTIFIER_H_