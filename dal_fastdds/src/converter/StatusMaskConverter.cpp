/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#include "dal_fastdds/converter/StatusMaskConverter.hpp"

StatusMaskConverter* StatusMaskConverter::singleton_ = nullptr;

StatusMaskConverter::StatusMaskConverter() {}

StatusMaskConverter* StatusMaskConverter::GetInstance()
{
    if (singleton_ == nullptr) {
        singleton_ = new StatusMaskConverter();
    }
    return singleton_;
}

dal_ret_t StatusMaskConverter::ConvertStatusMaskFromDalToFastdds(dal_status_mask_t d_mask,
                                                                 StatusMask* f_mask)
{
    (*f_mask) = StatusMask(d_mask);
    return DAL_RETCODE_OK;
}