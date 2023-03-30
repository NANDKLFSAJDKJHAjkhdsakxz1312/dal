#ifndef HELLOWORLDREADER_H
#define HELLOWORLDREADER_H

#include "ConfigParse.h"
#include "Listener.hpp"
#include "HelloWorld.h"
#include "HelloWorldTopicDataType.h"

class HelloWorldReader {
   public:
    // Reader construtor
    HelloWorldReader();

    // Reader destructor
    ~HelloWorldReader();

    // Reader initialization
    bool init(std::string topic_name);

    // Destroy reader
    void destroy();

    // Data subscription
    void run(uint32_t rec_limit);

   private:
    // Create an instance of HelloWorldTopicDataType
    HelloWorldTopicDataType helloworld_topic_type_;

    // Define DDS entities for the datareader
    dds::domain::DomainParticipant_ptr participant_;
    dds::topic::Topic_ptr topic_;
    dds::sub::Subscriber_ptr subscriber_;
    dds::sub::DataReader_ptr reader_;
    dds::topic::TopicQos topic_qos_;
    DDS::StatusMask mask_{DDS::AllStatusMask};

    // Define a child class of DataReaderListener to monitor status of
    // datareader
    class MyDataReaderListener : public MyReaderListener {
    public:
        MyDataReaderListener(HelloWorldReader* up) : up_(up) {}
        ~MyDataReaderListener() {}
        void on_data_available(dds::sub::DataReader* reader);

        HelloWorldReader* up_;
        uint32_t received_{0};

    } *reader_listener_;
};

#endif  // HELLOWORLDREADER_H
