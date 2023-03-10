/*
  © 2022 BLACK SESAME TECHNOLOGIES
 All rights reserved.
 (This product is licensed to: [Hanhai-ADSP Autonomous Driving Solution
 Platform] This computer software is protected by copyright law and
 international treaties. Use, reproduction, or distribution of this software is
 subject to the license agreement between you and Black Sesame Technologies.
 Unauthorized reproduction or distribution of this program, or any portion of
 it, may result in severe civil and criminal penalties and will be prosecuted to
 the maximum extent possible under the law.
*/

#ifndef _HMW_PARTICIPANT_MONITOR_H_
#define _HMW_PARTICIPANT_MONITOR_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "hmw/guid.h"
#include "hmw/hmw_string.h"

typedef enum hmw_participant_status_e
{
    HMW_PARTICIPANT_ONLINE = 0,
    HMW_PARTICIPANT_OFFLINE_NORMALLY = 1,
    HMW_PARTICIPANT_OFFLINE_ABNORMALLY = 2,
} hmw_participant_status_t;

typedef struct hmw_participant_monitor_info_s
{
    hmw_participant_status_t status;
    hmw_guid_t guid;
    string_t participant_name;

} hmw_participant_monitor_info_t;

typedef void (*hmw_participant_monitor_callback)(
    hmw_participant_monitor_info_t*, void*);

#ifdef __cplusplus
}
#endif

#endif  // _HMW_PARTICIPANT_MONITOR_H_
