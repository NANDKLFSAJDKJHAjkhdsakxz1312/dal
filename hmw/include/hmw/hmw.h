#ifndef HMW__H_
#define HMW__H_

#ifdef __cplusplus
extern "C"
{
#endif

#include "hmw/types.h"
#include "hmw/ret_types.h"

// APIs
void hmw_1(void);
int hmw_2(int);
void hmw_3(struct hmw_ds *);
void hmw_4(int, int);

// PARTICIPANT
hmw_domain_participant_t *
hmw_create_domain_participant(
    int16_t domain_id,
    hmw_qos_descriptor_t * qos);

hmw_ret_t
hmw_destroy_domain_participant(hmw_domain_participant_t * participant);

// TOPIC
hmw_topic_t *
hmw_create_topic(
    hmw_domain_participant_t * participant,
    const char * name);

hmw_ret_t
hmw_destroy_topic(hmw_topic_t * topic);

// PUBLISHER
hmw_publisher_t *
hmw_create_publisher(
    hmw_domain_participant_t * participant,
    hmw_qos_descriptor_t * qos);

hmw_ret_t
hmw_destroy_publisher(hmw_publisher_t * publisher);

// SUBSCRIBER
hmw_subscriber_t *
hmw_create_subscriber(
    hmw_domain_participant_t * participant,
    hmw_qos_descriptor_t * qos);

hmw_ret_t
hmw_destroy_subscriber(hmw_subscriber_t * subscriber);

// DATAWRITER
hmw_datawriter_t *
hmw_create_datawriter(
    hmw_publisher_t * publisher,
    hmw_topic_t * topic);

hmw_ret_t
hmw_destroy_datawriter(hmw_datawriter_t * datawriter);

hmw_ret_t
hmw_write(hmw_datawriter_t * datawriter);

// DATAREADER
hmw_datareader_t *
hmw_create_datareader(
    hmw_subscriber_t * subscriber,
    hmw_topic_t * topic);

hmw_ret_t
hmw_destroy_datareader(hmw_datareader_t * datareader);


#ifdef __cplusplus
}
#endif

#endif  // HMW__H_