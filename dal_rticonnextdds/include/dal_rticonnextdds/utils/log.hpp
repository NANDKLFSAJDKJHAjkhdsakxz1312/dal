/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#ifndef _DAL_RTICONNEXTDDS_LOG_HPP_
#define _DAL_RTICONNEXTDDS_LOG_HPP_

#include <iostream>

#define LOG_INFO() std::cout
#define LOG_ERROR() std::cerr
#define LOG_ERROR_WITH_LOCATION()                                                                  \
    std::cerr << "[" << __FILE__ << ":" << __LINE__ << " " << __FUNCTION__ << "][ERROR]: "
#define LOG_ENDL std::endl

#endif  // _DAL_RTICONNEXTDDS_LOG_HPP_