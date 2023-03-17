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

#ifndef _HMW_LOCATOR_H_
#define _HMW_LOCATOR_H_

#include "base_type.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum hmw_locator_kind_e
{
    HMW_LOCATOR_INVALID = 0,
    HMW_LOCATOR_KIND_INVALID,
    HMW_LOCATOR_KIND_RESERVED,
    HMW_LOCATOR_KIND_UDPv4,
    HMW_LOCATOR_KIND_UDPv6,
    HMW_LOCATOR_KIND_TCPv4,
    HMW_LOCATOR_KIND_TCPv6,
    HMW_LOCATOR_KIND_SHM,
    HMW_LOCATOR_ADDRESS_INVALID,
    HMW_LOCATOR_PORT_INVALID,
} hmw_locator_kind_t;

typedef struct hmw_locator_s
{
    hmw_locator_kind_t kind;
    octet address[16];
    uint32_t port;
} hmw_locator_t;

typedef hmw_locator_t hmw_unicast_locator_t;

typedef struct hmw_multicast_locators_s
{
    hmw_locator_t* locators;
    uint32_t num;
} hmw_multicast_locators_t;

#ifdef __cplusplus
}
#endif

#endif  // _HMW_LOCATOR_H_