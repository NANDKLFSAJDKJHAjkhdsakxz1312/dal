/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#include "dal_msg/dalidl_runtime_c/message_type_support_struct.h"
#include "dal_connextdds/type_support.hpp"

struct RtiTypeSupportImpl
{
    const dalidl_message_type_support_t* tsHandles_;
    DAL_Connext_MessageTypeSupport* cxtMsgTs_;
};
