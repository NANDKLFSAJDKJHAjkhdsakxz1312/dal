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

#ifndef _HMW_FASTDDS_LOG_HPP_
#define _HMW_FASTDDS_LOG_HPP_

#include <iostream>

#define LOG_INFO() std::cout
#define LOG_ERROR() std::cerr
#define LOG_ERROR_WITH_LOCATION()                                                                  \
    std::cerr << "[" << __FILE__ << ":" << __LINE__ << " " << __FUNCTION__ << "][ERROR]: "
#define LOG_ENDL std::endl

#endif  // _HMW_FASTDDS_LOG_HPP_