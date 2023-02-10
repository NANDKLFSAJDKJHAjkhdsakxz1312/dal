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
class SubListener : public DataReaderListener
{
public:

    SubListener() {}

    ~SubListener() override {}

    void on_subscription_matched(
            DataReader*,
            const SubscriptionMatchedStatus& info) override
    {
        if (info.current_count_change == 1)
        {
            std::cout << "Subscriber matched." << std::endl;
        }
        else if (info.current_count_change == -1)
        {
            std::cout << "Subscriber unmatched." << std::endl;
        }
        else
        {
            std::cout << info.current_count_change
                    << " is not a valid value for SubscriptionMatchedStatus current count change" << std::endl;
        }
    }

    void on_data_available(
            DataReader* reader) override
    {
        SampleInfo info;
        if (reader->take_next_sample(&hello_, &info) == hmw_ReturnCode_t::RETCODE_OK)
        {
            if (info.valid_data)
            {
                std::cout << "[reader] Message: " << hello_.message() << " with index: " << hello_.index()
                            << " RECEIVED." << std::endl;
            }
        }
    }

    HelloWorld hello_;
};

SubListener sub_listener;

hmw_datareader_t * hmw_subscriber_create_datareader(
    hmw_subscriber_t * sub,
    hmw_topic_description_t * topic_desc,
    DataReaderQos_t * qos,
    hmw_datareader_listener_t * listener,
    StatusMask_t mask)
{
    hmw_datareader_t * datareader = hmw_datareader_allocate();
    datareader->handle_ = ((Subscriber *)(sub->handle_))->create_datareader(
        (Topic *)(topic_desc->handle_), DATAREADER_QOS_DEFAULT, &sub_listener);
    
    return datareader;
}

hmw_ReturnCode_t hmw_subscriber_delete_datareader(
    hmw_subscriber_t * sub,
    hmw_datareader_t * reader)
{
    ((Subscriber *)(sub->handle_))->delete_datareader(
        (DataReader *)(reader->handle_));
    return RETCODE_OK;
}
