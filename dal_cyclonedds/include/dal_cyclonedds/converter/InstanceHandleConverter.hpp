/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#ifndef _DAL_CYCLONEDDS_INSTANCE_HANDLE_CONVERTER_HPP_
#define _DAL_CYCLONEDDS_INSTANCE_HANDLE_CONVERTER_HPP_

#include "dds/dds.h"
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

    dal_ret_t ConvertInstanceHandleFromDalToCyclonedds(dal_instance_handle_t* d_ins,
                                                    dds_instance_handle_t* c_ins);

    dal_ret_t ConvertInstanceHandleFromCycloneddsToDal(const dds_instance_handle_t* c_ins,
                                                    dal_instance_handle_t* d_ins);
};

#endif  // _DAL_CYCLONEDDS_INSTANCE_HANDLE_CONVERTER_HPP_