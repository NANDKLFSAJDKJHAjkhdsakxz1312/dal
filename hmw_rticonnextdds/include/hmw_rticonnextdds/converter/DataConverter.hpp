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

#ifndef _HMW_RTICONNEXTDDS_DATA_CONVERTER_HPP_
#define _HMW_RTICONNEXTDDS_DATA_CONVERTER_HPP_

#include "ndds/ndds_c.h"
// #include "ndds/ndds_cpp.h"
#include "hmw/base_type.h"

class DataConverter
{
protected:
    DataConverter();
    static DataConverter* singleton_;

public:
    DataConverter(DataConverter& other) = delete;
    void operator=(const DataConverter&) = delete;
    static DataConverter* GetInstance();

    void ConvertDataFromHmwToRtidds(hmw_data data, void** msg);
    void ConvertDataFromRtiddsToHmw(void** msg, hmw_data data);
};

#endif  // _HMW_RTICONNEXTDDS_DATA_CONVERTER_HPP_