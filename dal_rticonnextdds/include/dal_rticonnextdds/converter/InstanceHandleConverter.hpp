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

#ifndef _DAL_RTICONNEXTDDS_INSTANCE_HANDLE_CONVERTER_HPP_
#define _DAL_RTICONNEXTDDS_INSTANCE_HANDLE_CONVERTER_HPP_

#include "ndds/ndds_c.h"
#include "ndds/dds_c/dds_c_infrastructure.h"
#include "dal/ret_type.h"
#include "dal/instance_handle.h"

class InstanceHandleConverter
{
protected:
    InstanceHandleConverter();
    static InstanceHandleConverter* singleton_;

public:
    InstanceHandleConverter(InstanceHandleConverter& other) = delete;
    void operator=(const InstanceHandleConverter&) = delete;
    static InstanceHandleConverter* GetInstance();

    dal_ret_t ConvertInstanceHandleFromDalToRtidds(dal_instance_handle_t* d_ins,
                                                    DDS_InstanceHandle_t* r_ins);

    dal_ret_t ConvertInstanceHandleFromRtiddsToDal(const DDS_InstanceHandle_t* r_ins,
                                                    dal_instance_handle_t* d_ins);
};

#endif  // _DAL_RTICONNEXTDDS_INSTANCE_HANDLE_CONVERTER_HPP_