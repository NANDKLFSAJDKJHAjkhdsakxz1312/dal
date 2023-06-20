#include <iostream>
#include "hmw_rticonnextdds/utils/ParticipantMonitor.hpp"

int main(int argc, char *argv[])
{
    int domain_id = 0;
    if (argc == 2) {
        domain_id = std::atoi(argv[1]);
    }

    DDS_DomainParticipantQos qos;
    DDSTheParticipantFactory->get_default_participant_qos(qos);
    // qos.discovery.enable_endpoint_discovery = true;
    DDSDomainParticipant *participant = 
        DDSTheParticipantFactory->create_participant(domain_id, qos, nullptr, DDS_STATUS_MASK_NONE);
    if (!participant) {
        std::cout << "Failed to create participant." << std::endl;
        return -1;
    }
    
    // DDSSubscriber *suber = participant->create_subscriber(DDS_SUBSCRIBER_QOS_DEFAULT, nullptr, DDS_STATUS_MASK_NONE);
    DDSSubscriber *suber = participant->get_builtin_subscriber();
    if (!suber) {
        std::cout << "Failed to create suber." << std::endl;
        return -1;
    }
    
    const char *type_name = DDSParticipantBuiltinTopicDataTypeSupport::get_type_name ();
    DDS_ReturnCode_t retcode =
        DDSParticipantBuiltinTopicDataTypeSupport::register_type(participant, type_name);
    if (retcode != DDS_RETCODE_OK) {
        std::cout << "Failed to register type." << std::endl;
        return -1; 
    }

    std::cout << "DDS_PARTICIPANT_TOPIC_NAME: " << DDS_PARTICIPANT_TOPIC_NAME << std::endl;
    std::cout << "DDSParticipantBuiltinTopicDataTypeName: " << type_name << std::endl;
    // DDSTopic *topic = 
    //     participant->create_topic(DDS_PARTICIPANT_TOPIC_NAME, type_name, DDS_TOPIC_QOS_DEFAULT, nullptr, DDS_STATUS_MASK_NONE);
    
    // if (!topic) {
    //     std::cout << "Failed to create topic." << std::endl;
    //     return -1; 
    // }

    ParticipantBuiltinTopicDataListener listener;
    DDS_DataReaderQos reader_qos;
    suber->get_default_datareader_qos(reader_qos);
    // qos.discovery.enable_endpoint_discovery = true;
    // reader_qos.resource_limits.max_samples = 100;
    // reader_qos.resource_limits.initial_samples = 1;
    // DDSDataReader *reader = suber->create_datareader(topic, reader_qos, NULL, DDS_STATUS_MASK_ALL);
    DDSDataReader *reader = suber->lookup_datareader(DDS_PARTICIPANT_TOPIC_NAME);
    if (!reader) {
        std::cout << "Failed to create reader." << std::endl;
        return -1;   
    }
    retcode = reader->set_listener(&listener, DDS_STATUS_MASK_ALL);
    if (retcode != DDS_RETCODE_OK) {
        std::cout << "Failed to set reader listener." << std::endl;
        return -1; 
    }

    while (true);
    suber->delete_datareader(reader);
    // participant->delete_topic(topic);
    participant->delete_subscriber(suber);
    DDSTheParticipantFactory->delete_participant(participant);
}