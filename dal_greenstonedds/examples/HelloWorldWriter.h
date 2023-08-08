#ifndef HELLOWORLDWRITER_H
#define HELLOWORLDWRITER_H

#include "ConfigParse.h"
#include "Listener.hpp"
#include "HelloWorld.h"
#include "HelloWorldTopicDataType.h"

class HelloWorldWriter {
   public:
    // Writer constructor
    HelloWorldWriter();

    // Writer destructor
    ~HelloWorldWriter();

    // Writer initialization
    bool init(std::string topic_name);

    // Destroy writer
    void destroy();

    // Data publication
    // @param sample_count: number of samples to be sent
    // @param sleep_time: The interval between two samples (ms)
    void run(uint32_t sensor_id, uint32_t num_of_instances, uint32_t data_size, uint32_t sample_count, uint32_t sleep_time, uint32_t final_sleep, bool wait);

   private:
    // Create an instance of HelloWorld and HelloWorldTopicDataType
    HelloWorld helloworld_;
    HelloWorldTopicDataType helloworld_topic_type_;

    // Define DDS entities for the datawriter
    dds::domain::DomainParticipant_ptr participant_;
    dds::topic::Topic_ptr topic_;
    dds::pub::Publisher_ptr publisher_;
    dds::pub::DataWriter_ptr writer_;
    dds::topic::TopicQos topic_qos_;
    DDS::StatusMask mask_{DDS::AllStatusMask};
    DDS::InstanceHandle_t handle_;

    // Define a child class of DataWriterListener to monitor status of
    // datawriter
    class MyDataWriterListener : public MyWriterListener {
    public: 
        MyDataWriterListener() {}
        ~MyDataWriterListener() {}
    } *writer_listener_;
};

#endif  // HELLOWORLDWRITER_H
