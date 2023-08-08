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

#include <string.h>
#include "dal/allocator.h"
#include "dal/utils.h"

void* dal_allocate(size_t size)
{
    dal_utils_allocator_t allocator = dal_utils_get_allocator();
    void* ptr = allocator.allocate(size);
    if (ptr) {
        memset(ptr, 0, size);
    }
    return ptr;
}

void dal_free(void* ptr)
{
    dal_utils_allocator_t allocator = dal_utils_get_allocator();
    allocator.deallocate(ptr);
}

#define TEMPLATE_ALLOC_AND_FREE(Type)                                                              \
    dal_##Type##_t* dal_##Type##_allocate()                                                        \
    {                                                                                              \
        dal_utils_allocator_t allocator = dal_utils_get_allocator();                               \
        return (dal_##Type##_t*)dal_allocate(sizeof(dal_##Type##_t));                              \
    }                                                                                              \
                                                                                                   \
    void dal_##Type##_free(dal_##Type##_t* ptr)                                                    \
    {                                                                                              \
        dal_free(ptr);                                                                             \
    }

TEMPLATE_ALLOC_AND_FREE(domain_participant)
TEMPLATE_ALLOC_AND_FREE(topic)
TEMPLATE_ALLOC_AND_FREE(publisher)
TEMPLATE_ALLOC_AND_FREE(subscriber)
TEMPLATE_ALLOC_AND_FREE(datawriter)
TEMPLATE_ALLOC_AND_FREE(datareader)
TEMPLATE_ALLOC_AND_FREE(domain_participant_listener)
TEMPLATE_ALLOC_AND_FREE(topic_listener)
TEMPLATE_ALLOC_AND_FREE(publisher_listener)
TEMPLATE_ALLOC_AND_FREE(subscriber_listener)
TEMPLATE_ALLOC_AND_FREE(datawriter_listener)
TEMPLATE_ALLOC_AND_FREE(datareader_listener)
TEMPLATE_ALLOC_AND_FREE(domain_participant_qos)
TEMPLATE_ALLOC_AND_FREE(topic_qos)
TEMPLATE_ALLOC_AND_FREE(publisher_qos)
TEMPLATE_ALLOC_AND_FREE(subscriber_qos)
TEMPLATE_ALLOC_AND_FREE(datawriter_qos)
TEMPLATE_ALLOC_AND_FREE(datareader_qos)
TEMPLATE_ALLOC_AND_FREE(type_support)
