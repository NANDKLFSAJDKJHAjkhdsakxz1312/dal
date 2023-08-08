#include "HelloWorldWriter.h"

HelloWorldWriter::HelloWorldWriter() :
    participant_(nullptr), 
    topic_(nullptr), 
    publisher_(nullptr), 
    writer_(nullptr),
    writer_listener_(new MyDataWriterListener())
{
}

HelloWorldWriter::~HelloWorldWriter()
{
    delete writer_listener_;
}

bool HelloWorldWriter::init(std::string topic_name)
{
    // Create a participant from JSON configuration file
    participant_ = ConfigParse::GetInstance()->GetParticipantFromJson("participant_pub_cfg", nullptr, mask_);
    if (participant_ == nullptr)
    {
        return false;
    }

    // Create a topic named "HelloWorldTopic" with type HelloWorldTopicDataType
    participant_->registerType(&helloworld_topic_type_);
	std::string topic_type_name = helloworld_topic_type_.getName();
    topic_ = ConfigParse::GetInstance()->GetTopicFromJson("topic_cfg", participant_, topic_name, topic_type_name, nullptr, mask_);

    // Create a publisher that allows to create datawriters
    publisher_ = ConfigParse::GetInstance()->GetPubFromJson("publisher_cfg", participant_, nullptr, mask_);
    if (publisher_ == nullptr)
    {
        return false;
    }

    // Create a datawriter that will write data on topic named "HelloWorldTopic"
    writer_ = ConfigParse::GetInstance()->GetWriterFromJson("writer_cfg", publisher_, topic_, writer_listener_, mask_);
    if (writer_ == nullptr)
    {
        return false;
    }

    return true;
}

void HelloWorldWriter::destroy()
{
    if (publisher_->delete_datawriter(writer_) != DDS::RETCODE_OK)
        std::cout << "Delete writer error" << std::endl;
    if (participant_->delete_publisher(publisher_) != DDS::RETCODE_OK)
        std::cout << "Delete publisher error" << std::endl;
    if (participant_->delete_topic(topic_) != DDS::RETCODE_OK)
        std::cout << "Delete topic error" << std::endl;
    if (dds::domain::DomainParticipantFactory::get_instance()->delete_participant(participant_) != DDS::RETCODE_OK)
        std::cout << "Delete participant error" << std::endl;
}

void HelloWorldWriter::run(uint32_t sensor_id, uint32_t num_of_instances, uint32_t data_size, uint32_t sample_count, uint32_t sleep_time, uint32_t final_sleep, bool wait)
{
    if (wait)
    {
        std::cout << "\nWaiting for listeners to be matched..." << std::endl;

        while (!(writer_listener_->getNumberOfMatched() > 0)) {
            std::this_thread::sleep_for(std::chrono::milliseconds(1000));
        }

        std::cout << "Listeners have been matched successfully." << std::endl;
    }
        
    std::cout << "Sending data..." << std::endl; 
    std::this_thread::sleep_for(std::chrono::milliseconds(1000));

    for (uint32_t i = 1; i <= sample_count; i++)
    {   
        // User can modify the data to be written here
        helloworld_.id(sensor_id + (i - 1) % num_of_instances);
		helloworld_.index(i);
        helloworld_.message().resize(data_size, 'a');

        // Send data
        if (writer_->write(&helloworld_, handle_) == DDS::RETCODE_OK)
            std::cout << "[ID: " << helloworld_.id() << "; Index: " << helloworld_.index() << "; Message size: " << helloworld_.message().size() << " B] SENT" << std::endl;
        else
            std::cout << "[ID: " << helloworld_.id() << "; Index: " << helloworld_.index() << "; Message size: " << helloworld_.message().size() << " B] SENT FAILED!" << std::endl;        

        // Sleep for a period
        if (sleep_time > 0)
            std::this_thread::sleep_for(std::chrono::milliseconds(sleep_time));
    }

    std::this_thread::sleep_for(std::chrono::milliseconds(final_sleep));

    destroy();
}



