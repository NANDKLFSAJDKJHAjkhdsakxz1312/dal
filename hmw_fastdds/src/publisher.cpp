#include "hmw/allocator.h"
#include "hmw/publisher.h"

#include <fastdds/dds/publisher/Publisher.hpp>
#include <fastdds/dds/publisher/DataWriter.hpp>
#include <fastdds/dds/publisher/DataWriterListener.hpp>

#include "HelloWorldPubSubTypes.h"

using namespace eprosima::fastdds::dds;

// DATAWRITER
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