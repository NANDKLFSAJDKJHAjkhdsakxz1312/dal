/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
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