#ifndef HMW_ALLOCATORS_H_
#define HMW_ALLOCATORS_H_

#include "hmw/types.h"

#ifdef __cplusplus
extern "C"
{
#endif

void * hmw_allocate(size_t size);
void hmw_free(void * ptr);

hmw_domain_participant_t * hmw_domain_participant_allocate();
void hmw_domain_participant_free(hmw_domain_participant_t * ptr);

hmw_topic_t * hmw_topic_allocate();
void hmw_topic_free(hmw_topic_t * ptr);

hmw_publisher_t * hmw_publisher_allocate();
void hmw_publisher_free(hmw_publisher_t * ptr);

hmw_subscriber_t * hmw_subscriber_allocate();
void hmw_subscriber_free(hmw_subscriber_t * ptr);

hmw_datawriter_t * hmw_datawriter_allocate();
void hmw_datawriter_free(hmw_datawriter_t * ptr);

hmw_datareader_t * hmw_datareader_allocate();
void hmw_datareader_free(hmw_datareader_t * ptr);


#ifdef __cplusplus
}
#endif

#endif  // HMW_ALLOCATORS_H_
