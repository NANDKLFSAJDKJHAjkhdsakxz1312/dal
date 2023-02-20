/*
  © 2022 BLACK SESAME TECHNOLOGIES
 All rights reserved.
 (This product is licensed to: [Hanhai-ADSP Autonomous Driving Solution Platform]
 This computer software is protected by copyright law and international treaties.
 Use, reproduction, or distribution of this software is subject to the license agreement between you and Black Sesame Technologies.  
 Unauthorized reproduction or distribution of this program, or any portion of it, may result in severe civil and criminal penalties and will be prosecuted to the maximum extent possible under the law.
*/

#include "hmw/allocator.h"
#include "hmw/publisher.h"

#include <fastdds/dds/publisher/Publisher.hpp>
#include <fastdds/dds/publisher/DataWriter.hpp>
#include <fastdds/dds/publisher/DataWriterListener.hpp>

#include "HelloWorldPubSubTypes.h"

using namespace eprosima::fastdds::dds;

// DATAWRITER
static hmw_ret_t 
hmw_qos_to_fastdds_qos_datawriter(
    hmw_datawriter_qos_t * hqos,
    DataWriterQos * fqos)
{
    if (hqos == HMW_DATAWRITER_QOS_DEFAULT) {
        (*fqos) = DATAWRITER_QOS_DEFAULT;
        return RETCODE_OK;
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

    int seq_size = SIZE_SEQUENCE(octet, &hqos->user_data.value);
    if (0l != seq_size) {
        std::vector<eprosima::fastrtps::rtps::octet> vec;
        for (int i = 0; i < seq_size; i++) {
            octet val = 0;
            GET_ELEMENT_SEQUENCE(octet, &hqos->user_data.value, i, &val);
            vec.push_back(val);
        }
        fqos->user_data().data_vec(vec);
    }

    switch (hqos->ownership.kind) {
        default:
        case HMW_SHARED_OWNERSHIP_QOS: fqos->ownership().kind = SHARED_OWNERSHIP_QOS; break;
        case HMW_EXCLUSIVE_OWNERSHIP_QOS: fqos->ownership().kind = EXCLUSIVE_OWNERSHIP_QOS; break;
    }
    
    fqos->ownership_strength().value = hqos->ownership_strength.value;

    fqos->writer_data_lifecycle().autodispose_unregistered_instances =
        hqos->writer_data_lifecycle.autodispose_unregistered_instances;

    return RETCODE_OK;
}

class DataWriterListenerImpl : public DataWriterListener
{
public:
    DataWriterListenerImpl() {}

    DataWriterListenerImpl(hmw_datawriter_listener_callbacks_t callbacks):
        callbacks_(callbacks) {}

    ~DataWriterListenerImpl() override {}


    void on_liveliness_lost(
            DataWriter* writer,
            const LivelinessLostStatus& status) override {}
    void on_offered_deadline_missed(
            DataWriter* writer,
            const OfferedDeadlineMissedStatus& status) override {}
    void on_offered_incompatible_qos(
            DataWriter* writer,
            const OfferedIncompatibleQosStatus& status) override {}
    void on_publication_matched(
            DataWriter* writer,
            const PublicationMatchedStatus& info) override {}

private:
    hmw_datawriter_listener_callbacks_t callbacks_;
};

hmw_datawriter_listener_t *
hmw_init_datawriter_listener(hmw_datawriter_listener_callbacks_t * callbacks)
{
    hmw_datawriter_listener_t * listener = hmw_datawriter_listener_allocate();
    listener->handle_ = (void *)(new DataWriterListenerImpl(*callbacks));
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

hmw_datawriter_t * hmw_publisher_create_datawriter(
    hmw_publisher_t * pub,
    hmw_topic_t * topic, 
    hmw_datawriter_qos_t * qos,
    hmw_datawriter_listener_t * listener,
    hmw_status_mask_t mask)
{
    hmw_ret_t ret = RETCODE_OK;
    hmw_datawriter_t * datawriter = hmw_datawriter_allocate();

    DataWriterQos f_qos;
    ret = hmw_qos_to_fastdds_qos_datawriter(qos, &f_qos);
    if (!ret) {
        return nullptr;
    }
    
    StatusMask f_mask;
    ret = hmw_status_mask_to_fastdds_statusmask(mask, &f_mask);
    if (!ret) {
        return nullptr;
    }

    datawriter->handle_ = ((Publisher *)(pub->handle_))->create_datawriter(
        (Topic *)(topic->handle_), f_qos, (DataWriterListener *)listener->handle_, f_mask);
    
    return datawriter;
}

hmw_ret_t hmw_publisher_delete_datawriter(
    hmw_publisher_t * pub,
    hmw_datawriter_t * writer)
{
    ((Publisher *)(writer->handle_))->delete_datawriter(
        (DataWriter *)(writer->handle_));
    return RETCODE_OK;
}