/*
  © 2022 BLACK SESAME TECHNOLOGIES
 All rights reserved.
 (This product is licensed to: [Hanhai-ADSP Autonomous Driving Solution Platform]
 This computer software is protected by copyright law and international treaties.
 Use, reproduction, or distribution of this software is subject to the license agreement between you
 and Black Sesame Technologies. Unauthorized reproduction or distribution of this program, or any
 portion of it, may result in severe civil and criminal penalties and will be prosecuted to the
 maximum extent possible under the law.
*/

#ifndef _HMW_GUID_H_
#define _HMW_GUID_H_

#include <stdint.h>
#include "hmw/base_type.h"

#ifdef __cplusplus
extern "C" {
#endif

#define GUIDPREFIX_SIZE 12
#define ENTITYID_SIZE 4
#define GUID_SIZE (GUIDPREFIX_SIZE + ENTITYID_SIZE)

typedef struct hmw_guid_prefix_s
{
    uint8_t value[GUIDPREFIX_SIZE];
} hmw_guid_prefix_t;

typedef struct hmw_entityid_s
{
    uint8_t value[ENTITYID_SIZE];
} hmw_entityid_t;

typedef struct hmw_guid_s
{
    hmw_guid_prefix_t guidprefix;
    hmw_entityid_t entity_id;
} hmw_guid_t;

BOOLEAN hmw_guid_is_on_same_host(hmw_guid_t* guid_1, hmw_guid_t* guid_2);
BOOLEAN hmw_guid_is_on_same_process(hmw_guid_t* guid_1, hmw_guid_t* guid_2);
BOOLEAN hmw_guidprefix_is_same(hmw_guid_t* guid_1, hmw_guid_t* guid_2);

#ifdef __cplusplus
}
#endif

#endif  // _HMW_GUID_H_