#ifndef HMW_TOPIC_H_
#define HMW_TOPIC_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include "hmw/ret_type.h"
#include "hmw/base_type.h"

struct hmw_domain_participant_t;


typedef struct hmw_type_support_s
{
    void * handle_;
} hmw_type_support_t;

ReturnCode_t hmw_type_support_register_type(
    hmw_type_support_t * ts,
    hmw_domain_participant_t * participant,
    STRING type_name);
STRING hmw_type_support_get_type_name(hmw_type_support_t * ts);

struct hmw_topic_description_s
{
    STRING type_name;
    STRING name;
    hmw_domain_participant_t * participant;
} hmw_topic_description_t;

struct hmw_topic_s
{
    hmw_topic_description_t * desc;
} hmw_topic_t;

typedef struct hmw_topic_listener_s
{
    void * handle_;
    void (* on_inconsistent_topic)(hmw_topic_t *,
        InconsistentTopicStatus *);
} hmw_topic_listener_t;

ReturnCode_t hmw_topic_enable(hmw_topic_t * topic);
StatusCondition hmw_topic_get_statuscondition(hmw_topic_t * topic);
StatusMask hmw_topic_get_status_changes(hmw_topic_t * topic);
InstanceHandle_t hmw_topic_get_instance_handle(hmw_topic_t * topic);
ReturnCode_t hmw_topic_set_qos(hmw_topic_t * topic, TopicQos qos);
ReturnCode_t hmw_topic_get_qos(hmw_topic_t * topic, TopicQos * qos);
ReturnCode_t hmw_topic_set_listener(hmw_topic_t * topic, hmw_topic_listener_t * listener, StatusMask mask);
hmw_topic_listener_t * hmw_topic_get_listener(hmw_topic_t * topic);
// Access the status
ReturnCode_t hmw_topic_get_inconsistent_topic_status(hmw_topic_t * topic, InconsistentTopicStatus * a_status);

// interface ContentFilteredTopic : TopicDescription
// {
//     string get_filter_expression();
//     ReturnCode_t get_expression_parameters(
//         inout StringSeq);
//     ReturnCode_t set_expression_parameters(
//         in StringSeq expression_parameters);
//     Topic get_related_topic();
// };
// interface MultiTopic : TopicDescription
// {
//     string get_subscription_expression();
//     ReturnCode_t get_expression_parameters(
//         inout StringSeq);
//     ReturnCode_t set_expression_parameters(
//         in StringSeq expression_parameters);
// };
// ----------------------------------------------------------------------

#ifdef __cplusplus
}
#endif

#endif  // HMW_TOPIC_H_
