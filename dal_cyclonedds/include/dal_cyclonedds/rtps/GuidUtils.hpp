/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#ifndef _DAL_CYCLONEDDS_GUID_UTILS_HPP_
#define _DAL_CYCLONEDDS_GUID_UTILS_HPP_

#include "dal/guid.h"

std::string convertDalGuidToString(dal_guid_t* guid);

#endif // _DAL_CYCLONEDDS_GUID_UTILS_HPP_