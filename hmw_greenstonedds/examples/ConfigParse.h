#ifndef CONFIGPARSE_H
#define CONFIGPARSE_H

#include <vector>
#include <list>
#include <fstream>
#include "json.hpp"
#include "dds.h"

using json = nlohmann::json;

#define DECLARE_SINGLETON(classname)              \
public:                                           \
    ~classname() {}                               \
    static classname* GetInstance() {             \
        static classname instance;                \
        return &instance;                         \
    }                                             \
private:                                          \
    classname() {}

typedef std::shared_ptr<dds::domain::DomainParticipantQos> ParticipantQosPtr;
typedef std::shared_ptr<dds::pub::PublisherQos> PublisherQosPtr;
typedef std::shared_ptr<dds::sub::SubscriberQos> SubscriberQosPtr;
typedef std::shared_ptr<dds::pub::DataWriterQos> WriterQosPtr;
typedef std::shared_ptr<dds::sub::DataReaderQos> ReaderQosPtr;
typedef std::shared_ptr<dds::topic::TopicQos> TopicQosPtr;

class ConfigParse
{
public:
    bool LoadCfgFile(const std::string& cfg_path);

    ParticipantQosPtr GetParticipantQosFromJson(const char* participant_cfg_name);
    PublisherQosPtr GetPubQosFromJson(const char* publisher_cfg_name);
    SubscriberQosPtr GetSubQosFromJson(const char* subscriber_cfg_name);
    WriterQosPtr GetWriterQosFromJson(const char* writer_cfg_name);
    ReaderQosPtr GetReaderQosFromJson(const char* reader_cfg_name);
    TopicQosPtr GetTopicQosFromJson(const char* topic_cfg_name);

    dds::domain::DomainParticipant_ptr GetParticipantFromJson(const char* participant_cfg_name,
                                                              dds::domain::DomainParticipantListener* listener,
                                                              DDS::StatusMask mask);


    dds::pub::Publisher_ptr GetPubFromJson(const char* publisher_cfg_name,
                                           dds::domain::DomainParticipant_ptr dp,
                                           dds::pub::PublisherListener* listener,
                                           DDS::StatusMask mask);


    dds::sub::Subscriber_ptr GetSubFromJson(const char* subscriber_cfg_name,
                                            dds::domain::DomainParticipant_ptr dp,
                                            dds::sub::SubscriberListener* listener,
                                            DDS::StatusMask mask);


    dds::pub::DataWriter_ptr GetWriterFromJson(const char* writer_cfg_name,
                                               dds::pub::Publisher_ptr pub,
                                               dds::topic::Topic_ptr topic,
                                               dds::pub::DataWriterListener* listener,
                                               DDS::StatusMask mask);


    dds::sub::DataReader_ptr GetReaderFromJson(const char* reader_cfg_name,
                                               dds::sub::Subscriber_ptr sub,
                                               dds::topic::Topic_ptr topic,
                                               dds::sub::DataReaderListener* listener,
                                               DDS::StatusMask mask);

    dds::topic::Topic_ptr GetTopicFromJson(const char* topic_cfg_name,
                                           dds::domain::DomainParticipant_ptr dp,
                                           std::string& topic_name,
                                           std::string& topic_type_name,
                                           dds::topic::TopicListener* listener,
                                           DDS::StatusMask mask);

private:
    Locator_t GetLocatorFromAddr(std::string& addr);
    void SetSecurityQos(ParticipantQosPtr qos);

private:
    json j;
    bool initialized{false};

    DECLARE_SINGLETON(ConfigParse)
};

#endif //CONFIGPARSE_H
