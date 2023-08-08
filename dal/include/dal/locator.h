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

#ifndef _DAL_LOCATOR_H_
#define _DAL_LOCATOR_H_

#include "base_type.h"

#ifdef __cplusplus
extern "C" {
#endif

#define DAL_LOCATOR_ADDR_LEN 16

typedef enum dal_locator_kind_e
{
    DAL_LOCATOR_INVALID = 0,
    DAL_LOCATOR_KIND_INVALID,
    DAL_LOCATOR_KIND_RESERVED,
    DAL_LOCATOR_KIND_UDPv4,
    DAL_LOCATOR_KIND_UDPv6,
    DAL_LOCATOR_KIND_TCPv4,
    DAL_LOCATOR_KIND_TCPv6,
    DAL_LOCATOR_KIND_SHM,
    DAL_LOCATOR_ADDRESS_INVALID,
    DAL_LOCATOR_PORT_INVALID,
} dal_locator_kind_t;

typedef struct dal_locator_s
{
    dal_locator_kind_t kind;
    octet address[DAL_LOCATOR_ADDR_LEN];
    uint32_t port;
} dal_locator_t;

typedef dal_locator_t dal_unicast_locator_t;

#ifdef __cplusplus
}
#endif

#endif  // _DAL_LOCATOR_H_