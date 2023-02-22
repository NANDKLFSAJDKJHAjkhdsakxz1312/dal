/*
  © 2022 BLACK SESAME TECHNOLOGIES
 All rights reserved.
 (This product is licensed to: [Hanhai-ADSP Autonomous Driving Solution Platform]
 This computer software is protected by copyright law and international treaties.
 Use, reproduction, or distribution of this software is subject to the license agreement between you and Black Sesame Technologies.  
 Unauthorized reproduction or distribution of this program, or any portion of it, may result in severe civil and criminal penalties and will be prosecuted to the maximum extent possible under the law.
*/

#include <string.h>

#include "hmw/allocator.h"
#include "hmw/utils.h"

void * hmw_allocate(size_t size)
{
    hmw_utils_allocator_t allocator = hmw_utils_get_allocator();
    void * ptr = allocator.allocate(size);
    if (ptr) {
        memset(ptr, 0, size);
    }
    return ptr;
}

void hmw_free(void * ptr)
{
    hmw_utils_allocator_t allocator = hmw_utils_get_allocator();
    allocator.deallocate(ptr);
}

hmw_domain_participant_t * hmw_domain_participant_allocate()
{
    hmw_utils_allocator_t allocator = hmw_utils_get_allocator();
    return (hmw_domain_participant_t *)
        hmw_allocate(sizeof(hmw_domain_participant_t));
}

void hmw_domain_participant_free(hmw_domain_participant_t * ptr)
{
    hmw_free(ptr);
}

hmw_topic_t * hmw_topic_allocate()
{
    hmw_utils_allocator_t allocator = hmw_utils_get_allocator();
    return (hmw_topic_t *)
        hmw_allocate(sizeof(hmw_topic_t));
}

void hmw_topic_free(hmw_topic_t * ptr)
{
    hmw_free(ptr);
}

hmw_topic_description_t * hmw_topic_description_allocate()
{
    hmw_utils_allocator_t allocator = hmw_utils_get_allocator();
    return (hmw_topic_description_t *)
        hmw_allocate(sizeof(hmw_topic_description_t));
}

void hmw_topic_description_free(hmw_topic_description_t * ptr)
{
    hmw_free(ptr);
}

hmw_publisher_t * hmw_publisher_allocate()
{
    hmw_utils_allocator_t allocator = hmw_utils_get_allocator();
    return (hmw_publisher_t *)
        hmw_allocate(sizeof(hmw_publisher_t));
}

void hmw_publisher_free(hmw_publisher_t * ptr)
{
    hmw_free(ptr);
}

hmw_subscriber_t * hmw_subscriber_allocate()
{
    hmw_utils_allocator_t allocator = hmw_utils_get_allocator();
    return (hmw_subscriber_t *)
        hmw_allocate(sizeof(hmw_subscriber_t));
}

void hmw_subscriber_free(hmw_subscriber_t * ptr)
{
    hmw_free(ptr);
}

hmw_datawriter_t * hmw_datawriter_allocate()
{
    hmw_utils_allocator_t allocator = hmw_utils_get_allocator();
    return (hmw_datawriter_t *)
        hmw_allocate(sizeof(hmw_datawriter_t));
}

void hmw_datawriter_free(hmw_datawriter_t * ptr)
{
    hmw_free(ptr);
}

hmw_datareader_t * hmw_datareader_allocate()
{
    hmw_utils_allocator_t allocator = hmw_utils_get_allocator();
    return (hmw_datareader_t *)
        hmw_allocate(sizeof(hmw_datareader_t));
}

void hmw_datareader_free(hmw_datareader_t * ptr)
{
    hmw_free(ptr);
}

hmw_domain_participant_listener_t * hmw_domain_participant_listener_allocate()
{
    hmw_utils_allocator_t allocator = hmw_utils_get_allocator();
    return (hmw_domain_participant_listener_t *)
        hmw_allocate(sizeof(hmw_domain_participant_listener_t));
}

void hmw_domain_participant_listener_free(hmw_domain_participant_listener_t * ptr)
{
    hmw_free(ptr);
}

hmw_topic_listener_t * hmw_topic_listener_allocate()
{
    hmw_utils_allocator_t allocator = hmw_utils_get_allocator();
    return (hmw_topic_listener_t *)
        hmw_allocate(sizeof(hmw_topic_listener_t));
}

void hmw_topic_listener_free(hmw_topic_listener_t * ptr)
{
    hmw_free(ptr);
}

hmw_publisher_listener_t * hmw_publisher_listener_allocate()
{
    hmw_utils_allocator_t allocator = hmw_utils_get_allocator();
    return (hmw_publisher_listener_t *)
        hmw_allocate(sizeof(hmw_publisher_listener_t));    
}

void hmw_publisher_listener_free(hmw_publisher_listener_t * ptr)
{
    hmw_free(ptr);
}

hmw_subscriber_listener_t * hmw_subscriber_listener_allocate()
{
    hmw_utils_allocator_t allocator = hmw_utils_get_allocator();
    return (hmw_subscriber_listener_t *)
        hmw_allocate(sizeof(hmw_subscriber_listener_t));     
}

void hmw_subscriber_listener_free(hmw_subscriber_listener_t * ptr)
{
    hmw_free(ptr);
}

hmw_datawriter_listener_t * hmw_datawriter_listener_allocate()
{
    hmw_utils_allocator_t allocator = hmw_utils_get_allocator();
    return (hmw_datawriter_listener_t *)
        hmw_allocate(sizeof(hmw_datawriter_listener_t));     
}

void hmw_datawriter_listener_free(hmw_datawriter_listener_t * ptr)
{
    hmw_free(ptr);
}

hmw_datareader_listener_t * hmw_datareader_listener_allocate()
{
    hmw_utils_allocator_t allocator = hmw_utils_get_allocator();
    return (hmw_datareader_listener_t *)
        hmw_allocate(sizeof(hmw_datareader_listener_t));    
}
void hmw_datareader_listener_free(hmw_datareader_listener_t * ptr)
{
    hmw_free(ptr);
}

hmw_domain_participant_qos_t * hmw_domain_participant_qos_allocate()
{
    hmw_utils_allocator_t allocator = hmw_utils_get_allocator();
    return (hmw_domain_participant_qos_t *)
        hmw_allocate(sizeof(hmw_domain_participant_qos_t));    
}

void hmw_domain_participant_qos_free(hmw_domain_participant_qos_t * ptr)
{
    hmw_free(ptr);
}

hmw_topic_qos_t * hmw_topic_qos_allocate()
{
    hmw_utils_allocator_t allocator = hmw_utils_get_allocator();
    return (hmw_topic_qos_t *)
        hmw_allocate(sizeof(hmw_topic_qos_t));
}

void hmw_topic_qos_free(hmw_topic_qos_t * ptr)
{
    hmw_free(ptr);
}

hmw_publisher_qos_t * hmw_publisher_qos_allocate()
{
    hmw_utils_allocator_t allocator = hmw_utils_get_allocator();
    return (hmw_publisher_qos_t *)
        hmw_allocate(sizeof(hmw_publisher_qos_t));
}

void hmw_publisher_qos_free(hmw_publisher_qos_t * ptr)
{
    hmw_free(ptr);
}

hmw_subscriber_qos_t * hmw_subscriber_qos_allocate()
{
    hmw_utils_allocator_t allocator = hmw_utils_get_allocator();
    return (hmw_subscriber_qos_t *)
        hmw_allocate(sizeof(hmw_subscriber_qos_t));
}

void hmw_subscriber_qos_free(hmw_subscriber_qos_t * ptr)
{
    hmw_free(ptr);
}

hmw_datawriter_qos_t * hmw_datawriter_qos_allocate()
{
    hmw_utils_allocator_t allocator = hmw_utils_get_allocator();
    return (hmw_datawriter_qos_t *)
        hmw_allocate(sizeof(hmw_datawriter_qos_t));
}

void hmw_datawriter_qos_free(hmw_datawriter_qos_t * ptr)
{
    hmw_free(ptr);
}

hmw_datareader_qos_t * hmw_datareader_qos_allocate()
{
    hmw_utils_allocator_t allocator = hmw_utils_get_allocator();
    return (hmw_datareader_qos_t *)
        hmw_allocate(sizeof(hmw_datareader_qos_t));
}

void hmw_datareader_qos_free(hmw_datareader_qos_t * ptr)
{
    hmw_free(ptr);
}

hmw_type_support_t * hmw_type_support_allocate()
{
    hmw_utils_allocator_t allocator = hmw_utils_get_allocator();
    return (hmw_type_support_t *)
        hmw_allocate(sizeof(hmw_type_support_t));
}

void hmw_type_support_free(hmw_type_support_t * ptr)
{
    hmw_free(ptr);
}
