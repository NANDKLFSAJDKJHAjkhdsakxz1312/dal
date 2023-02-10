#ifndef HMW_TOPIC_H_
#define HMW_TOPIC_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include "hmw/ret_type.h"
#include "hmw/base_type.h"
#include "hmw/status.h"

#ifndef HMW_DOMAIN_PARTICIPANT_H_
typedef struct hmw_domain_participant_s hmw_domain_participant_t;
#endif


typedef struct hmw_type_support_s
{
    void * handle_;
} hmw_type_support_t;

hmw_ReturnCode_t hmw_type_support_register_type(
    hmw_type_support_t * ts,
    hmw_domain_participant_t * participant,
    STRING type_name);
STRING hmw_type_support_get_type_name(hmw_type_support_t * ts);

typedef struct hmw_topic_description_s
{
    void* handle_;
} hmw_topic_description_t;

typedef struct hmw_topic_s
{
    void* handle_;
} hmw_topic_t;

typedef struct hmw_topic_listener_s
{
    void * handle_;
    void (* on_inconsistent_topic)(hmw_topic_t *,
        InconsistentTopicStatus_t *);
} hmw_topic_listener_t;

hmw_ReturnCode_t hmw_topic_enable(hmw_topic_t * topic);
StatusCondition hmw_topic_get_statuscondition(hmw_topic_t * topic);
StatusMask_t hmw_topic_get_status_changes(hmw_topic_t * topic);
InstanceHandle_t hmw_topic_get_instance_handle(hmw_topic_t * topic);
hmw_ReturnCode_t hmw_topic_set_qos(hmw_topic_t * topic, TopicQos_t qos);
hmw_ReturnCode_t hmw_topic_get_qos(hmw_topic_t * topic, TopicQos_t * qos);
hmw_ReturnCode_t hmw_topic_set_listener(hmw_topic_t * topic, hmw_topic_listener_t * listener, StatusMask_t mask);
hmw_topic_listener_t * hmw_topic_get_listener(hmw_topic_t * topic);
// Access the status
hmw_ReturnCode_t hmw_topic_get_inconsistent_topic_status(hmw_topic_t * topic, InconsistentTopicStatus_t * a_status);

// interface ContentFilteredTopic : TopicDescription
// {
//     string get_filter_expression();
//     hmw_ReturnCode_t get_expression_parameters(
//         inout StringSeq);
//     hmw_ReturnCode_t set_expression_parameters(
//         in StringSeq expression_parameters);
//     Topic get_related_topic();
// };
// interface MultiTopic : TopicDescription
// {
//     string get_subscription_expression();
//     hmw_ReturnCode_t get_expression_parameters(
//         inout StringSeq);
//     hmw_ReturnCode_t set_expression_parameters(
//         in StringSeq expression_parameters);
// };
// ----------------------------------------------------------------------

#ifdef __cplusplus
}
#endif

#endif  // HMW_TOPIC_H_
