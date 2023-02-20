/*
  © 2022 BLACK SESAME TECHNOLOGIES
 All rights reserved.
 (This product is licensed to: [Hanhai-ADSP Autonomous Driving Solution Platform]
 This computer software is protected by copyright law and international treaties.
 Use, reproduction, or distribution of this software is subject to the license agreement between you and Black Sesame Technologies.  
 Unauthorized reproduction or distribution of this program, or any portion of it, may result in severe civil and criminal penalties and will be prosecuted to the maximum extent possible under the law.
*/

#include <iostream>

#include "hmw/allocator.h"
#include "hmw/subscriber.h"

#include <fastdds/dds/domain/DomainParticipant.hpp>
#include <fastdds/dds/subscriber/Subscriber.hpp>
#include <fastdds/dds/subscriber/DataReader.hpp>
#include <fastdds/dds/subscriber/DataReaderListener.hpp>

#include "HelloWorldPubSubTypes.h"

using namespace eprosima::fastdds::dds;

// DATAREADER
static hmw_ret_t 
hmw_qos_to_fastdds_qos_datareader(
    hmw_datareader_qos_t * hqos,
    DataReaderQos * fqos)
{
    if (hqos == HMW_DATAREADER_QOS_DEFAULT) {
        (*fqos) = DATAREADER_QOS_DEFAULT;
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
    
    fqos->time_based_filter().minimum_separation.seconds =
        hqos->time_based_filter.minimum_separation.sec;
    fqos->time_based_filter().minimum_separation.nanosec =
        hqos->time_based_filter.minimum_separation.nanosec;

    fqos->reader_data_lifecycle().autopurge_no_writer_samples_delay.seconds =
        hqos->reader_data_lifecycle.autopurge_nowriter_samples_delay.sec;
    fqos->reader_data_lifecycle().autopurge_no_writer_samples_delay.nanosec =
        hqos->reader_data_lifecycle.autopurge_nowriter_samples_delay.nanosec;
    fqos->reader_data_lifecycle().autopurge_disposed_samples_delay.seconds =
        hqos->reader_data_lifecycle.autopurge_disposed_samples_delay.sec;
    fqos->reader_data_lifecycle().autopurge_disposed_samples_delay.nanosec =
        hqos->reader_data_lifecycle.autopurge_disposed_samples_delay.nanosec;

    return RETCODE_OK;
}

class DataReaderListenerImpl : public DataReaderListener
{
public:
    DataReaderListenerImpl() {}

    DataReaderListenerImpl(hmw_datareader_listener_callbacks_t callbacks):
        callbacks_(callbacks) {}

    ~DataReaderListenerImpl() override {}

    void on_sample_lost(
            DataReader* reader,
            const SampleLostStatus& status) override {}
    void on_data_available(
            DataReader* reader) {}
    void on_sample_rejected(
            DataReader* reader,
            const SampleRejectedStatus& status) override {}
    void on_liveliness_changed(
            DataReader* reader,
            const LivelinessChangedStatus& status) override {}
    void on_requested_deadline_missed(
            DataReader* reader,
            const DeadlineMissedStatus& status) override {}
    void on_requested_incompatible_qos(
            DataReader* reader,
            const RequestedIncompatibleQosStatus& status) override {}
    void on_subscription_matched(
            DataReader* reader,
            const SubscriptionMatchedStatus& info) override {}

private:
    hmw_datareader_listener_callbacks_t callbacks_;
};

hmw_datareader_listener_t *
hmw_init_datareader_listener(hmw_datareader_listener_callbacks_t * callbacks)
{
    hmw_datareader_listener_t * listener = hmw_datareader_listener_allocate();
    listener->handle_ = (void *)(new DataReaderListenerImpl(*callbacks));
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

hmw_datareader_t * hmw_subscriber_create_datareader(
    hmw_subscriber_t * sub,
    hmw_topic_description_t * topic_desc,
    hmw_datareader_qos_t * qos,
    hmw_datareader_listener_t * listener,
    hmw_status_mask_t mask)
{
    hmw_ret_t ret = RETCODE_OK;
    hmw_datareader_t * datareader = hmw_datareader_allocate();

    DataReaderQos f_qos;
    ret = hmw_qos_to_fastdds_qos_datareader(qos, &f_qos);
    if (!ret) {
        return nullptr;
    }

    StatusMask f_mask;
    ret = hmw_status_mask_to_fastdds_statusmask(mask, &f_mask);
    if (!ret) {
        return nullptr;
    }

    datareader->handle_ = ((Subscriber *)(sub->handle_))->create_datareader(
        (Topic *)(topic_desc->handle_), f_qos, (DataReaderListener *)listener->handle_, f_mask);
    
    return datareader;
}

hmw_ret_t hmw_subscriber_delete_datareader(
    hmw_subscriber_t * sub,
    hmw_datareader_t * reader)
{
    ((Subscriber *)(sub->handle_))->delete_datareader(
        (DataReader *)(reader->handle_));
    return RETCODE_OK;
}
