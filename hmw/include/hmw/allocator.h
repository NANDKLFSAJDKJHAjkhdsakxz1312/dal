/*
  © 2022 BLACK SESAME TECHNOLOGIES
 All rights reserved.
 (This product is licensed to: [Hanhai-ADSP Autonomous Driving Solution Platform]
 This computer software is protected by copyright law and international treaties.
 Use, reproduction, or distribution of this software is subject to the license agreement between you and Black Sesame Technologies.  
 Unauthorized reproduction or distribution of this program, or any portion of it, may result in severe civil and criminal penalties and will be prosecuted to the maximum extent possible under the law.
*/

#ifndef HMW_ALLOCATOR_H_
#define HMW_ALLOCATOR_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stddef.h>

#include "hmw/domain_participant.h"
#include "hmw/topic.h"
#include "hmw/publisher.h"
#include "hmw/subscriber.h"

// common
void * hmw_allocate(size_t size);
void hmw_free(void * ptr);

// entity
hmw_domain_participant_t * hmw_domain_participant_allocate();
void hmw_domain_participant_free(hmw_domain_participant_t * ptr);

hmw_topic_t * hmw_topic_allocate();
void hmw_topic_free(hmw_topic_t * ptr);

hmw_topic_description_t * hmw_topic_description_allocate();
void hmw_topic_description_free(hmw_topic_description_t * ptr);

hmw_publisher_t * hmw_publisher_allocate();
void hmw_publisher_free(hmw_publisher_t * ptr);

hmw_subscriber_t * hmw_subscriber_allocate();
void hmw_subscriber_free(hmw_subscriber_t * ptr);

hmw_datawriter_t * hmw_datawriter_allocate();
void hmw_datawriter_free(hmw_datawriter_t * ptr);

hmw_datareader_t * hmw_datareader_allocate();
void hmw_datareader_free(hmw_datareader_t * ptr);

// listener
hmw_domain_participant_listener_t * hmw_domain_participant_listener_allocate();
void hmw_domain_participant_listener_free(hmw_domain_participant_listener_t * ptr);

hmw_topic_listener_t * hmw_topic_listener_allocate();
void hmw_topic_listener_free(hmw_topic_listener_t * ptr);

hmw_publisher_listener_t * hmw_publisher_listener_allocate();
void hmw_publisher_listener_free(hmw_publisher_listener_t * ptr);

hmw_subscriber_listener_t * hmw_subscriber_listener_allocate();
void hmw_subscriber_listener_free(hmw_subscriber_listener_t * ptr);

hmw_datawriter_listener_t * hmw_datawriter_listener_allocate();
void hmw_datawriter_listener_free(hmw_datawriter_listener_t * ptr);

hmw_datareader_listener_t * hmw_datareader_listener_allocate();
void hmw_datareader_listener_free(hmw_datareader_listener_t * ptr);

// qos
hmw_domain_participant_qos_t * hmw_domain_participant_qos_allocate();
void hmw_domain_participant_qos_free(hmw_domain_participant_qos_t * ptr);

hmw_topic_qos_t * hmw_topic_qos_allocate();
void hmw_topic_qos_free(hmw_topic_qos_t * ptr);

hmw_publisher_qos_t * hmw_publisher_qos_allocate();
void hmw_publisher_qos_free(hmw_publisher_qos_t * ptr);

hmw_subscriber_qos_t * hmw_subscriber_qos_allocate();
void hmw_subscriber_qos_free(hmw_subscriber_qos_t * ptr);

hmw_datawriter_qos_t * hmw_datawriter_qos_allocate();
void hmw_datawriter_qos_free(hmw_datawriter_qos_t * ptr);

hmw_datareader_qos_t * hmw_datareader_qos_allocate();
void hmw_datareader_qos_free(hmw_datareader_qos_t * ptr);

// type support
hmw_type_support_t * hmw_type_support_allocate();
void hmw_type_support_free(hmw_type_support_t * ts);

#ifdef __cplusplus
}
#endif

#endif  // HMW_ALLOCATOR_H_
