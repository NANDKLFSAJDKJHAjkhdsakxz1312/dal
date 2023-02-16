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
            vec.push_back(GET_ELEMENT_SEQUENCE(octet, &hqos->user_data.value, i));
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

class PubListener : public DataWriterListener
{
public:

    PubListener()
        : matched_(0)
    {
    }

    ~PubListener() override
    {
    }

    void on_publication_matched(
            DataWriter*,
            const PublicationMatchedStatus& info) override
    {
        if (info.current_count_change == 1)
        {
            matched_ = info.total_count;
            std::cout << "Publisher matched." << std::endl;
        }
        else if (info.current_count_change == -1)
        {
            matched_ = info.total_count;
            std::cout << "Publisher unmatched." << std::endl;
        }
        else
        {
            std::cout << info.current_count_change
                    << " is not a valid value for PublicationMatchedStatus current count change." << std::endl;
        }
    }

    std::atomic_int matched_;

};

PubListener pubListener;

hmw_datawriter_t * hmw_publisher_create_datawriter(
    hmw_publisher_t * pub,
    hmw_topic_t * topic, 
    hmw_datawriter_qos_t * qos,
    hmw_datawriter_listener_t * listener,
    hmw_status_mask_t mask)
{
    hmw_datawriter_t * datawriter = hmw_datawriter_allocate();
    datawriter->handle_ = ((Publisher *)(pub->handle_))->create_datawriter(
        (Topic *)(topic->handle_), DATAWRITER_QOS_DEFAULT, &pubListener);
    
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