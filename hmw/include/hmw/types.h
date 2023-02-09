#ifndef TYPES__H_
#define TYPES__H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

#include "hmw/localhost.h"
#include "hmw/ret_types.h"

// Data Structures for test
struct hmw_ds
{
    int _a;
    int _b;
};

/////////////////////////////////////////////////////////////////////////////////////////
///////////                                                                   ///////////
///////////    PARTICIPANT                                                    ///////////
///////////                                                                   ///////////
/////////////////////////////////////////////////////////////////////////////////////////
// enum class hmw_publishing_mode_t
// {
//     ASYNCHRONOUS,  // Asynchronous publishing mode
//     SYNCHRONOUS,   // Synchronous publishing mode
//     AUTO           // Use publishing mode set in XML file or default
// };

typedef struct hmw_participant_listener_s
{
    void * data;
} hmw_participant_listener_t;

typedef struct hmw_domain_participant_s
{
    const char * implementation_identifier;
    int16_t domain_id;
    hmw_localhost_only_t localhost_only;
    void * data;
    void * qos;
    hmw_participant_listener_t * listener;
    // hmw_publishing_mode_t publishing_mode;
} hmw_domain_participant_t;

/////////////////////////////////////////////////////////////////////////////////////////
///////////                                                                   ///////////
///////////    TOPIC                                                          ///////////
///////////                                                                   ///////////
/////////////////////////////////////////////////////////////////////////////////////////
typedef struct hmw_topic_listener_s
{
    void * data;
} hmw_topic_listener_t;

typedef struct hmw_topic_s
{
    const char * topic_name;
    const char * msg_type_name;
    void * data;
    void * qos;
    hmw_domain_participant_t * participant;
} hmw_topic_t;

/////////////////////////////////////////////////////////////////////////////////////////
///////////                                                                   ///////////
///////////    QOS                                                            ///////////
///////////                                                                   ///////////
/////////////////////////////////////////////////////////////////////////////////////////
typedef enum hmw_qos_history_policy_e
{
    HMW_QOS_HISTORY_SYSTEM_DEFAULT,
    HMW_QOS_HISTORY_KEEP_LAST,
    HMW_QOS_HISTORY_KEEP_ALL,
    HMW_QOS_HISTORY_UNKNOWN
} hmw_qos_history_policy_t;

typedef enum hmw_qos_reliability_policy_e
{
    HMW_QOS_RELIABILITY_SYSTEM_DEFAULT,
    HMW_QOS_RELIABILITY_RELIABLE,
    HMW_QOS_RELIABILITY_BEST_EFFORT,
    HMW_QOS_RELIABILITY_UNKNOWN
} hmw_qos_reliability_policy_t;

typedef enum hmw_qos_durability_policy_e
{
    HMW_QOS_DURABILITY_SYSTEM_DEFAULT,
    HMW_QOS_DURABILITY_TRANSIENT_LOCAL,
    HMW_QOS_DURABILITY_VOLATILE,
    HMW_QOS_DURABILITY_UNKNOWN
} hmw_qos_durability_policy_t;

typedef struct hmw_qos_descriptor_s
{
    enum hmw_qos_history_policy_e history;
    enum hmw_qos_reliability_policy_e reliability;
    enum hmw_qos_durability_policy_e durability;

    // size_t depth;
    // struct hmw_time_s deadline;
    // struct hmw_time_s lifespan;
    // enum hmw_qos_liveliness_policy_e liveliness;
    // struct hmw_time_s liveliness_lease_duration;
} hmw_qos_descriptor_t;

/////////////////////////////////////////////////////////////////////////////////////////
///////////                                                                   ///////////
///////////    PUBLISHER                                                      ///////////
///////////                                                                   ///////////
/////////////////////////////////////////////////////////////////////////////////////////
typedef struct hmw_pub_listener_s
{
    void * data;
} hmw_pub_listener_t;

typedef struct hmw_publisher_s
{
    void * data;
    void * qos;
    hmw_pub_listener_t * listener;
    hmw_domain_participant_t * participant;
} hmw_publisher_t;

typedef struct hmw_datawriter_listener_s
{
    void * data;
} hmw_datawriter_listener_t;

typedef struct hmw_datawriter_s
{
    void * data;
    void * qos;
    hmw_datawriter_listener_t * listener;
    hmw_publisher_t * publisher;
} hmw_datawriter_t;

/////////////////////////////////////////////////////////////////////////////////////////
///////////                                                                   ///////////
///////////    SUBSCRIBER                                                     ///////////
///////////                                                                   ///////////
/////////////////////////////////////////////////////////////////////////////////////////
typedef struct hmw_sub_listener_s
{
    void * data;
} hmw_sub_listener_t;

typedef struct hmw_subscriber_s
{
    void * data;
    void * qos;
    hmw_sub_listener_t * listener;
    hmw_domain_participant_t * participant;
} hmw_subscriber_t;

typedef struct hmw_datareader_listener_s
{
    void * data;
} hmw_datareader_listener_t;

typedef struct hmw_datareader_s
{
    void * data;
    void * qos;
    hmw_datareader_listener_t * listener;
    hmw_subscriber_t * subscriber;
} hmw_datareader_t;

/////////////////////////////////////////////////////////////////////////////////////////
///////////                                                                   ///////////
///////////    SERVICE                                                        ///////////
///////////                                                                   ///////////
/////////////////////////////////////////////////////////////////////////////////////////
typedef struct hmw_service_s
{
    void * data;
} hmw_service_t;

/////////////////////////////////////////////////////////////////////////////////////////
///////////                                                                   ///////////
///////////    CLIENT                                                         ///////////
///////////                                                                   ///////////
/////////////////////////////////////////////////////////////////////////////////////////
typedef struct hmw_client_s
{
    void * data;
} hmw_client_t;

#ifdef __cplusplus
}
#endif

#endif  // TYPES__H_