#include "HelloWorldReader.h"


void HelloWorldReader::MyDataReaderListener::on_data_available(dds::sub::DataReader *reader)
{
    ++received_;
    
    // Retrieve data
    HelloWorld helloworld;
    DDS::SampleInfo info;
    
    if (reader->take_next_sample(&helloworld, info) == DDS::RETCODE_OK)
    {
        std::cout << "[ID: " << helloworld.id() << "; Index: " << helloworld.index() << "; Received: " << received_ << "; Message size: " << helloworld.message().size() << " B] RECEIVED" << std::endl;
    }
}


HelloWorldReader::HelloWorldReader() :
	participant_(nullptr),
    topic_(nullptr),
	subscriber_(nullptr),
	reader_(nullptr),
    reader_listener_(new MyDataReaderListener(this))
{
}

HelloWorldReader::~HelloWorldReader()
{
    delete reader_listener_;
}

bool HelloWorldReader::init(std::string topic_name)
{
    // Create a participant from JSON configuration file
    participant_ = ConfigParse::GetInstance()->GetParticipantFromJson("participant_sub_cfg", nullptr, mask_);
    if (participant_ == nullptr)
    {
        return false;
    }

    // Create a topic named "HelloWorldTopic" with type HelloWorldTopicDataType
    participant_->registerType(&helloworld_topic_type_);
	std::string topic_type_name = helloworld_topic_type_.getName();
    topic_ = ConfigParse::GetInstance()->GetTopicFromJson("topic_cfg", participant_, topic_name, topic_type_name, nullptr, mask_);

    // Create a subscriber that allows to create datareaders
    subscriber_ = ConfigParse::GetInstance()->GetSubFromJson("subscriber_cfg", participant_, nullptr, mask_);
    if (subscriber_ == nullptr)
    {
        return false;
    }

    // Create a datareader that will read data on topic named "HelloWorldTopic"
    reader_ = ConfigParse::GetInstance()->GetReaderFromJson("reader_cfg", subscriber_, topic_, reader_listener_, mask_);
    if (reader_ == nullptr)
    {
        return false;
    }

    return true;
}

void HelloWorldReader::destroy()
{
    if (subscriber_->delete_datareader(reader_) != DDS::RETCODE_OK)
        std::cout << "Delete reader error" << std::endl;
    if (participant_->delete_subscriber(subscriber_) != DDS::RETCODE_OK)
        std::cout << "Delete subscriber error" << std::endl;
    if (participant_->delete_topic(topic_) != DDS::RETCODE_OK)
        std::cout << "Delete topic error" << std::endl;
    if (dds::domain::DomainParticipantFactory::get_instance()->delete_participant(participant_) != DDS::RETCODE_OK)
        std::cout << "Delete participant error" << std::endl;
}

void HelloWorldReader::run(uint32_t rec_limit)
{
    std::cout << "\nWaiting for listeners to be matched..." << std::endl;

    while (!(reader_listener_->getNumberOfMatched() > 0))
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    }

    std::cout << "Listeners have been matched successfully.\n\nReceiving data..." << std::endl; 


    while ((reader_listener_->getNumberOfMatched() > 0) && (reader_listener_->received_ < rec_limit))
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    }

    destroy();
}
