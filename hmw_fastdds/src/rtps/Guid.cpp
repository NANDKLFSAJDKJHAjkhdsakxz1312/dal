/*
  © 2022 BLACK SESAME TECHNOLOGIES
 All rights reserved.
 (This product is licensed to: [Hanhai-ADSP Autonomous Driving Solution
 Platform] This computer software is protected by copyright law and
 international treaties. Use, reproduction, or distribution of this software is
 subject to the license agreement between you and Black Sesame Technologies.
 Unauthorized reproduction or distribution of this program, or any portion of
 it, may result in severe civil and criminal penalties and will be prosecuted to
 the maximum extent possible under the law.
*/

#include "hmw/guid.h"

#include <fastdds/rtps/common/Guid.h>

const uint8_t same_host_byte_num = 4;
const uint8_t same_proc_byte_num = 8;

BOOLEAN hmw_guid_is_on_same_host(hmw_guid_t* guid_1, hmw_guid_t* guid_2)
{
    return memcmp(guid_1->guidprefix.value,
                  guid_2->guidprefix.value,
                  same_host_byte_num) == 0;
}

BOOLEAN hmw_guid_is_on_same_process(hmw_guid_t* guid_1, hmw_guid_t* guid_2)
{
    return memcmp(guid_1->guidprefix.value,
                  guid_2->guidprefix.value,
                  same_proc_byte_num) == 0;
}

BOOLEAN hmw_guidprefix_is_same(hmw_guid_t* guid_1, hmw_guid_t* guid_2)
{
    return memcmp(guid_1->guidprefix.value,
                  guid_2->guidprefix.value,
                  same_host_byte_num + same_proc_byte_num) == 0;
}
