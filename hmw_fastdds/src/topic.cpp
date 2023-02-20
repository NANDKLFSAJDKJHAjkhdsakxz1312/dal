/*
  © 2022 BLACK SESAME TECHNOLOGIES
 All rights reserved.
 (This product is licensed to: [Hanhai-ADSP Autonomous Driving Solution Platform]
 This computer software is protected by copyright law and international treaties.
 Use, reproduction, or distribution of this software is subject to the license agreement between you and Black Sesame Technologies.  
 Unauthorized reproduction or distribution of this program, or any portion of it, may result in severe civil and criminal penalties and will be prosecuted to the maximum extent possible under the law.
*/

#include "hmw/allocator.h"
#include "hmw/topic.h"

#include <fastdds/dds/domain/DomainParticipant.hpp>
#include <fastdds/dds/topic/TopicListener.hpp>
#include <fastdds/dds/topic/TypeSupport.hpp>

#include "HelloWorldPubSubTypes.h"

using namespace eprosima::fastdds::dds;

// TOPIC
static hmw_ret_t 
hmw_qos_to_fastdds_qos_topic(
    hmw_topic_qos_t * hqos,
    TopicQos * fqos)
{
    if (hqos == HMW_TOPIC_QOS_DEFAULT) {
        (*fqos) = TOPIC_QOS_DEFAULT;
        return RETCODE_OK;
    }

    int seq_size = SIZE_SEQUENCE(octet, &hqos->topic_data.value);
    if (0l != seq_size) {
        std::vector<eprosima::fastrtps::rtps::octet> vec;
        for (int i = 0; i < seq_size; i++) {
            octet val = 0;
            GET_ELEMENT_SEQUENCE(octet, &hqos->topic_data.value, i, &val);
            vec.push_back(val);
        }
        fqos->topic_data().data_vec(vec);
    }

    switch (hqos->durability.kind) {
        default:
        case HMW_VOLATILE_DURABILITY_QOS:
            fqos->durability().kind = VOLATILE_DURABILITY_QOS; break;
        case HMW_TRANSIENT_LOCAL_DURABILITY_QOS:
            fqos->durability().kind = TRANSIENT_LOCAL_DURABILITY_QOS; break;
        case HMW_TRANSIENT_DURABILITY_QOS:
            fqos->durability().kind = TRANSIENT_DURABILITY_QOS; break;
        case HMW_PERSISTENT_DURABILITY_QOS:
            fqos->durability().kind = PERSISTENT_DURABILITY_QOS; break;
    }

    fqos->durability_service().service_cleanup_delay.seconds =
        hqos->durability_service.service_cleanup_delay.sec;
    fqos->durability_service().service_cleanup_delay.nanosec =
        hqos->durability_service.service_cleanup_delay.nanosec;
    switch (hqos->durability_service.history_kind) {
        default:
        case HMW_KEEP_LAST_HISTORY_QOS:
            fqos->durability_service().history_kind = KEEP_LAST_HISTORY_QOS; break;
        case HMW_KEEP_ALL_HISTORY_QOS:
            fqos->durability_service().history_kind = KEEP_ALL_HISTORY_QOS; break;
    }
    fqos->durability_service().history_depth = hqos->durability_service.history_depth;
    fqos->durability_service().max_samples = hqos->durability_service.max_samples;
    fqos->durability_service().max_instances = hqos->durability_service.max_instances;
    fqos->durability_service().max_samples_per_instance =
        hqos->durability_service.max_samples_per_instance;

    fqos->deadline().period.seconds = hqos->deadline.period.sec;
    fqos->deadline().period.nanosec = hqos->deadline.period.nanosec;

    fqos->latency_budget().duration.seconds = hqos->latency_budget.duration.sec;
    fqos->latency_budget().duration.nanosec = hqos->latency_budget.duration.nanosec;

    switch (hqos->liveliness.kind) {
        default:
        case HMW_AUTOMATIC_LIVELINESS_QOS:
            fqos->liveliness().kind = AUTOMATIC_LIVELINESS_QOS; break;
        case HMW_MANUAL_BY_PARTICIPANT_LIVELINESS_QOS:
            fqos->liveliness().kind = MANUAL_BY_PARTICIPANT_LIVELINESS_QOS; break;
        case HMW_MANUAL_BY_TOPIC_LIVELINESS_QOS:
            fqos->liveliness().kind = MANUAL_BY_TOPIC_LIVELINESS_QOS; break;
    }
    fqos->liveliness().lease_duration.seconds = hqos->liveliness.lease_duration.sec;
    fqos->liveliness().lease_duration.nanosec = hqos->liveliness.lease_duration.nanosec;
    
    switch (hqos->reliability.kind) {
        default:
        case HMW_BEST_EFFORT_RELIABILITY_QOS:
            fqos->reliability().kind = BEST_EFFORT_RELIABILITY_QOS; break;
        case HMW_RELIABLE_RELIABILITY_QOS:
            fqos->reliability().kind = RELIABLE_RELIABILITY_QOS; break;
    }
    fqos->reliability().max_blocking_time.seconds = hqos->reliability.max_blocking_time.sec;
    fqos->reliability().max_blocking_time.nanosec = hqos->reliability.max_blocking_time.nanosec;

    switch (hqos->destination_order.kind) {
        default:
        case HMW_BY_RECEPTION_TIMESTAMP_DESTINATIONORDER_QOS:
            fqos->destination_order().kind = BY_RECEPTION_TIMESTAMP_DESTINATIONORDER_QOS; break;
        case HMW_BY_SOURCE_TIMESTAMP_DESTINATIONORDER_QOS:
            fqos->destination_order().kind = BY_SOURCE_TIMESTAMP_DESTINATIONORDER_QOS; break;
    }
    
    switch (hqos->history.kind) {
        default:
        case HMW_KEEP_LAST_HISTORY_QOS:
            fqos->history().kind = KEEP_LAST_HISTORY_QOS; break;
        case HMW_KEEP_ALL_HISTORY_QOS:
            fqos->history().kind = KEEP_LAST_HISTORY_QOS; break;
    }
    fqos->history().depth = hqos->history.depth;

    fqos->resource_limits().max_samples = hqos->resource_limits.max_samples;
    fqos->resource_limits().max_instances = hqos->resource_limits.max_instances;
    fqos->resource_limits().max_samples_per_instance =
        hqos->resource_limits.max_samples_per_instance;

    fqos->transport_priority().value = hqos->transport_priority.value;

    fqos->lifespan().duration.seconds = hqos->lifespan.duration.sec;
    fqos->lifespan().duration.nanosec = hqos->lifespan.duration.nanosec;

    switch (hqos->ownership.kind) {
        default:
        case HMW_SHARED_OWNERSHIP_QOS: fqos->ownership().kind = SHARED_OWNERSHIP_QOS; break;
        case HMW_EXCLUSIVE_OWNERSHIP_QOS: fqos->ownership().kind = EXCLUSIVE_OWNERSHIP_QOS; break;
    }

    return RETCODE_OK;
}

class TopicListenerImpl : public TopicListener
{
public:
    TopicListenerImpl() {}

    TopicListenerImpl(hmw_topic_listener_callbacks_t callbacks):
        callbacks_(callbacks) {}

    ~TopicListenerImpl() override {}

    void on_inconsistent_topic(
            Topic* topic,
            InconsistentTopicStatus status) override {}

private:
    hmw_topic_listener_callbacks_t callbacks_;
};

hmw_topic_listener_t *
hmw_init_topic_listener(hmw_topic_listener_callbacks_t * callbacks)
{
    hmw_topic_listener_t * listener = hmw_topic_listener_allocate();
    listener->handle_ = (void *)(new TopicListenerImpl(*callbacks));
    return listener;
}

static hmw_ret_t
hmw_status_mask_to_fastdds_statusmask(
    hmw_status_mask_t hmask,
    StatusMask * fmask)
{
    (*fmask) = StatusMask(hmask);
    return RETCODE_OK;
}

hmw_topic_t * hmw_domain_participant_create_topic(
    hmw_domain_participant_t * participant,
    const char * topic_name,
    const char * type_name,
    hmw_topic_qos_t * qos,
    hmw_topic_listener_t * listener,
    hmw_status_mask_t mask)
{
    hmw_ret_t ret = RETCODE_OK;
    hmw_topic_t * topic = hmw_topic_allocate();

    TopicQos f_qos;
    ret = hmw_qos_to_fastdds_qos_topic(qos, &f_qos);
    if (!ret) {
        return nullptr;
    }

    StatusMask f_mask;
    ret = hmw_status_mask_to_fastdds_statusmask(mask, &f_mask);
    if (!ret) {
        return nullptr;
    }

    TypeSupport type = (TypeSupport)new HelloWorldPubSubType();
    type.register_type((DomainParticipant *)(participant->handle_));

    topic->handle_ = ((DomainParticipant *)(participant->handle_))->create_topic(
        "HelloWorldTopic", "HelloWorld", f_qos, (TopicListener *)listener->handle_, f_mask);

    return topic;
}

hmw_ret_t hmw_domain_participant_delete_topic(
    hmw_domain_participant_t * participant,
    hmw_topic_t * topic)
{
    ((DomainParticipant *)(participant->handle_))->delete_topic(
        (Topic *)topic->handle_);
    return RETCODE_OK;
}