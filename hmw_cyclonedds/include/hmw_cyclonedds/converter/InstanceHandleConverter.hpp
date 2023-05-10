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

#ifndef _HMW_CYCLONEDDS_INSTANCE_HANDLE_CONVERTER_HPP_
#define _HMW_CYCLONEDDS_INSTANCE_HANDLE_CONVERTER_HPP_

#include "cyclonedds/dds/dds.h"
#include "hmw/ret_type.h"
#include "hmw/instance_handle.h"

class InstanceHandleConverter
{
protected:
    InstanceHandleConverter();
    static InstanceHandleConverter* singleton_;

public:
    InstanceHandleConverter(InstanceHandleConverter& other) = delete;
    void operator=(const InstanceHandleConverter&) = delete;
    static InstanceHandleConverter* GetInstance();

    hmw_ret_t ConvertInstanceHandleFromHmwToCyclonedds(hmw_instance_handle_t* h_ins,
                                                    dds_instance_handle_t* c_ins);

    hmw_ret_t ConvertInstanceHandleFromCycloneddsToHmw(const dds_instance_handle_t* c_ins,
                                                    hmw_instance_handle_t* h_ins);
};

#endif  // _HMW_CYCLONEDDS_INSTANCE_HANDLE_CONVERTER_HPP_