#include <iostream>

#include "hmw/init.h"
#include "hmw/hmw.h"

// #include <fastdds/dds/domain/DomainParticipantFactory.hpp>
// #include <fastdds/dds/domain/DomainParticipant.hpp>
// #include <fastdds/dds/topic/TypeSupport.hpp>
// #include <fastdds/dds/publisher/Publisher.hpp>
// #include <fastdds/dds/publisher/DataWriter.hpp>
// #include <fastdds/dds/publisher/DataWriterListener.hpp>
// #include <fastdds/dds/subscriber/Subscriber.hpp>
// #include <fastdds/dds/subscriber/DataReader.hpp>
// #include <fastdds/dds/subscriber/DataReaderListener.hpp>
// #include <fastdds/dds/subscriber/SampleInfo.hpp>

// #include "HelloWorldPubSubTypes.h"

// using namespace eprosima::fastdds::dds;

void hmw_1(void)
{
    std::cout << "hmw_1" << std::endl;
}

int hmw_2(int a)
{
    std::cout << "hmw_2:" << a << std::endl;

    return 0;
}

void hmw_3(struct hmw_ds * ds)
{
    std::cout << "hmw_3: a = " << ds->_a  << ", b = " << ds->_b << std::endl;
}

void hmw_4(int a, int b)
{
    std::cout << "hmw_4: " << a+b << std::endl;
}

// PARTICIPANT
// hmw_domain_participant_t *
// hmw_create_domain_participant(
//     int16_t domain_id,
//     hmw_qos_descriptor_t * qos)
// {
//     hmw_domain_participant_t * participant = hmw_domain_participant_allocate();

//     DomainParticipantQos participantQos;
//     auto factory = DomainParticipantFactory::get_instance();
//     participant->data = factory->create_participant(domain_id, participantQos);

//     return participant;
// }

// hmw_ret_t
// hmw_destroy_domain_participant(hmw_domain_participant_t * participant)
// {
//     hmw_domain_participant_free(participant);
//     return HMW_RET_OK;
// }

// // TOPIC
// hmw_topic_t *
// hmw_create_topic(
//     hmw_domain_participant_t * participant,
//     const char * name)
// {
//     hmw_topic_t * topic = hmw_topic_allocate();

//     TypeSupport type = (TypeSupport)new HelloWorldPubSubType();
//     type.register_type((DomainParticipant *)(participant->data));

//     topic->topic_name = name;
//     topic->data = ((DomainParticipant *)(participant->data))->create_topic(
//         topic->topic_name, "HelloWorld", TOPIC_QOS_DEFAULT);
//     topic->participant = participant;

//     return topic;
// }

// hmw_ret_t
// hmw_destroy_topic(hmw_topic_t * topic)
// {
//     ((DomainParticipant *)(topic->participant))->delete_topic(
//         (Topic *)topic->data);
//     return HMW_RET_OK;
// }

// // PUBLISHER
// hmw_publisher_t *
// hmw_create_publisher(
//     hmw_domain_participant_t * participant,
//     hmw_qos_descriptor_t * qos)
// {
//     hmw_publisher_t * publisher = hmw_publisher_allocate();
//     publisher->data = ((DomainParticipant *)(participant->data))->create_publisher(
//         PUBLISHER_QOS_DEFAULT, nullptr);

//     return publisher;
// }

// hmw_ret_t
// hmw_destroy_publisher(hmw_publisher_t * publisher)
// {
//     ((DomainParticipant *)(publisher->participant))->delete_publisher(
//         (Publisher *)publisher->data);
//     return HMW_RET_OK;
// }

// // SUBSCRIBER
// hmw_subscriber_t *
// hmw_create_subscriber(
//     hmw_domain_participant_t * participant,
//     hmw_qos_descriptor_t * qos)
// {
//     hmw_subscriber_t * subscriber = hmw_subscriber_allocate();
//     subscriber->data = ((DomainParticipant *)(participant->data))->create_subscriber(
//         SUBSCRIBER_QOS_DEFAULT, nullptr);

//     return subscriber;
// }

// hmw_ret_t
// hmw_destroy_subscriber(hmw_subscriber_t * subscriber)
// {
//     ((DomainParticipant *)(subscriber->participant))->delete_subscriber(
//         (Subscriber *)(subscriber->data));
//     return HMW_RET_OK;
// }

// // DATAWRITER
// class PubListener : public DataWriterListener
// {
// public:

//     PubListener()
//         : matched_(0)
//     {
//     }

//     ~PubListener() override
//     {
//     }

//     void on_publication_matched(
//             DataWriter*,
//             const PublicationMatchedStatus& info) override
//     {
//         if (info.current_count_change == 1)
//         {
//             matched_ = info.total_count;
//             std::cout << "Publisher matched." << std::endl;
//         }
//         else if (info.current_count_change == -1)
//         {
//             matched_ = info.total_count;
//             std::cout << "Publisher unmatched." << std::endl;
//         }
//         else
//         {
//             std::cout << info.current_count_change
//                     << " is not a valid value for PublicationMatchedStatus current count change." << std::endl;
//         }
//     }

//     std::atomic_int matched_;

// };

// PubListener pubListener;

// hmw_datawriter_t *
// hmw_create_datawriter(
//     hmw_publisher_t * publisher,
//     hmw_topic_t * topic)
// {
//     hmw_datawriter_t * datawriter = hmw_datawriter_allocate();
//     datawriter->data = ((Publisher *)(publisher->data))->create_datawriter(
//         (Topic *)(topic->data), DATAWRITER_QOS_DEFAULT, &pubListener);
    
//     return datawriter;
// }

// hmw_ret_t
// hmw_destroy_datawriter(hmw_datawriter_t * datawriter)
// {
//     ((Publisher *)(datawriter->publisher))->delete_datawriter(
//         (DataWriter *)(datawriter->data));
//     return HMW_RET_OK;
// }

// hmw_ret_t
// hmw_write(hmw_datawriter_t * datawriter)
// {
//     HelloWorld hello_;
//     hello_.index(555);
//     hello_.message("hahaha");
//     ((DataWriter *)(datawriter->data))->write(&hello_);
//     std::cout << "[writer] write..." << std::endl;

//     return HMW_RET_OK;
// }

// // DATAREADER
// class SubListener : public DataReaderListener
// {
// public:

//     SubListener() {}

//     ~SubListener() override {}

//     void on_subscription_matched(
//             DataReader*,
//             const SubscriptionMatchedStatus& info) override
//     {
//         if (info.current_count_change == 1)
//         {
//             std::cout << "Subscriber matched." << std::endl;
//         }
//         else if (info.current_count_change == -1)
//         {
//             std::cout << "Subscriber unmatched." << std::endl;
//         }
//         else
//         {
//             std::cout << info.current_count_change
//                     << " is not a valid value for SubscriptionMatchedStatus current count change" << std::endl;
//         }
//     }

//     void on_data_available(
//             DataReader* reader) override
//     {
//         SampleInfo info;
//         if (reader->take_next_sample(&hello_, &info) == ReturnCode_t::RETCODE_OK)
//         {
//             if (info.valid_data)
//             {
//                 std::cout << "[reader] Message: " << hello_.message() << " with index: " << hello_.index()
//                             << " RECEIVED." << std::endl;
//             }
//         }
//     }

//     HelloWorld hello_;
// };

// SubListener sub_listener;

// hmw_datareader_t *
// hmw_create_datareader(
//     hmw_subscriber_t * subscriber,
//     hmw_topic_t * topic)
// {
//     hmw_datareader_t * datareader = hmw_datareader_allocate();
//     datareader->data = ((Subscriber *)(subscriber->data))->create_datareader(
//         (Topic *)(topic->data), DATAREADER_QOS_DEFAULT, &sub_listener);
    
//     return datareader;
// }

// hmw_ret_t
// hmw_destroy_datareader(hmw_datareader_t * datareader)
// {
//     ((Subscriber *)(datareader->subscriber))->delete_datareader(
//         (DataReader *)(datareader->data));
//     return HMW_RET_OK;
// }