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

#ifndef _INSTANCE_HANDLE_CONVERTER_HPP_
#define _INSTANCE_HANDLE_CONVERTER_HPP_

#include "dal/ret_type.h"
#include "dal/instance_handle.h"
#include <greenstoneDDS/rtps/InstanceHandle.h>
class InstanceHandleConverter
{
protected:
    InstanceHandleConverter();
    static InstanceHandleConverter* singleton_;

public:
    InstanceHandleConverter(InstanceHandleConverter& other) = delete;
    void operator=(const InstanceHandleConverter&) = delete;
    static InstanceHandleConverter* GetInstance();

    dal_ret_t ConvertInstanceHandleFromDalToGsdds(dal_instance_handle_t* h_instance_handle,
                                                  DDS::InstanceHandle_t* g_instance_handle);

    dal_ret_t ConvertInstanceHandleFromGsddsToDal(DDS::InstanceHandle_t* g_instance_handle,
                                                  dal_instance_handle_t* h_instance_handle);
};

#endif  // _INSTANCE_HANDLE_CONVERTER_HPP_