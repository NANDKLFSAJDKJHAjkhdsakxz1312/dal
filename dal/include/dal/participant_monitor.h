/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#ifndef _DAL_PARTICIPANT_MONITOR_H_
#define _DAL_PARTICIPANT_MONITOR_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "dal/guid.h"
#include "dal/dal_string.h"

typedef enum dal_participant_status_e
{
    DAL_PARTICIPANT_ONLINE = 0,
    DAL_PARTICIPANT_OFFLINE_NORMALLY = 1,
    DAL_PARTICIPANT_OFFLINE_ABNORMALLY = 2,
} dal_participant_status_t;

typedef struct dal_participant_monitor_info_s
{
    dal_participant_status_t status;
    dal_guid_t guid;
    dal_string_t participant_name;

} dal_participant_monitor_info_t;

typedef void (*dal_participant_monitor_callback)(dal_participant_monitor_info_t*, void*);

#ifdef __cplusplus
}
#endif

#endif  // _DAL_PARTICIPANT_MONITOR_H_
