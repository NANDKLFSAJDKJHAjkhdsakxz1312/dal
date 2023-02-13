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

void * hmw_allocate(size_t size);
void hmw_free(void * ptr);

hmw_domain_participant_t * hmw_domain_participant_allocate();
void hmw_domain_participant_free(hmw_domain_participant_t * ptr);

hmw_topic_t * hmw_topic_allocate();
void hmw_topic_free(hmw_topic_t * ptr);

hmw_topic_description_t * hmw_topic_description_allocate();
void hmw_topic__description_free(hmw_topic_t * ptr);

hmw_publisher_t * hmw_publisher_allocate();
void hmw_publisher_free(hmw_publisher_t * ptr);

hmw_subscriber_t * hmw_subscriber_allocate();
void hmw_subscriber_free(hmw_subscriber_t * ptr);

hmw_datawriter_t * hmw_datawriter_allocate();
void hmw_datawriter_free(hmw_datawriter_t * ptr);

hmw_datareader_t * hmw_datareader_allocate();
void hmw_datareader_free(hmw_datareader_t * ptr);

hmw_domain_participant_listener_t * hmw_domain_participant_listener_allocate();
void hmw_domain_participant_listener_free(hmw_domain_participant_listener_t * ptr);

#ifdef __cplusplus
}
#endif

#endif  // HMW_ALLOCATOR_H_
