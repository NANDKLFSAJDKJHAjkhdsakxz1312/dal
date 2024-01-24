/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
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