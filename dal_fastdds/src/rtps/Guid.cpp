/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#include "dal/guid.h"
#include <fastdds/rtps/common/Guid.h>

const uint8_t same_host_byte_num = 4;
const uint8_t same_proc_byte_num = 8;

BOOLEAN dal_guid_is_on_same_host(dal_guid_t* guid_1, dal_guid_t* guid_2)
{
    return memcmp(guid_1->guidprefix.value, guid_2->guidprefix.value, same_host_byte_num) == 0;
}

BOOLEAN dal_guid_is_on_same_process(dal_guid_t* guid_1, dal_guid_t* guid_2)
{
    return memcmp(guid_1->guidprefix.value, guid_2->guidprefix.value, same_proc_byte_num) == 0;
}

BOOLEAN dal_guidprefix_is_same(dal_guid_t* guid_1, dal_guid_t* guid_2)
{
    return memcmp(guid_1->guidprefix.value,
                  guid_2->guidprefix.value,
                  GUIDPREFIX_SIZE) == 0;
}
