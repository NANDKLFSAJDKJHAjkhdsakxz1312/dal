/**
*Author: zz
*Date: 2020/12/13
*Desc: 
*/
#ifndef __GSTONE_DOMAINPARTICIPANT_API_H
#define __GSTONE_DOMAINPARTICIPANT_API_H

#include "../dds_base_type.h"
#include "../core/Entity.h"
#include "DomainParticipantQos.h"
#include "../pub/Publisher.h"
#include "../sub/Subscriber.h"
#include "../topic/Topic.h"
#include "../core/ForwardDeclaration.h"
#include "../topic/TopicDescription.h"
#include "../topic/ContentFilteredTopic.h"
#include "../topic/MultiTopic.h"
#include "../sub/SubscriberQos.h"
#include "../sub/DataReaderQos.h"
#include "../pub/PublisherQos.h"
#include "../pub/DataWriterQos.h"
#include "../topic/TopicQos.h"
// #include "rtps/TopicDataType.h"
#include "gs_dds_def.h"
#include "topic/ParticipantBuiltinTopicData.h"
#include "topic/TopicBuiltinTopicData.h"

__GS_DDS4CPP_BEGIN_DECLS

namespace dds
{
namespace domain
{
    enum class RemoteParticipantStatus
    {
        ONLINE,
        OFFLINE
    };

    class RemoteParticipantInfo
    {
    public:
        RemoteParticipantInfo() = delete;
        RemoteParticipantInfo(const gstone::core::GUID &guid,
                              const RemoteParticipantStatus &status,
                              const gstone::ParticipantBuiltinTopicData &data)
            : mInstanceHandle(guid),
              mStatus(status)
        {
            memcpy(mData.key.value, data.key.value, 16);
            mData.user_data.value.assign(data.user_data.value.begin(), data.user_data.value.end());
        }

    public:
        DDS::InstanceHandle_t mInstanceHandle;
        RemoteParticipantStatus mStatus;
        gstone::ParticipantBuiltinTopicData mData;
    };

    class GS_DDS4CPP_API DomainParticipant : public dds::core::Entity
    {
        public:
            typedef dds::sub::SubscriberQos SubscriberQos;
            typedef dds::sub::DataReaderQos DataReaderQos;
            typedef dds::pub::PublisherQos PublisherQos;
            typedef dds::pub::DataWriterQos DataWriterQos;
            typedef dds::topic::TopicQos TopicQos;
            typedef dds::core::StringSeq StringSeq;
            typedef dds::core::HandleSeq HandleSeq;
        public:
            //domainparticipant's interfaces.
            virtual DDS::ReturnCode_t set_qos(const DomainParticipantQos &qos)=0;
            virtual DDS::ReturnCode_t get_qos(DomainParticipantQos &qos)=0;
            virtual dds::pub::Publisher_ptr create_publisher(PublisherQos &qosPolicy, dds::pub::PublisherListener *pListener, DDS::StatusMask mask)=0;
            virtual DDS::ReturnCode_t delete_publisher(dds::pub::Publisher_ptr publisher)=0;
            virtual dds::sub::Subscriber_ptr create_subscriber(SubscriberQos &qosPolicy, dds::sub::SubscriberListener *pListener, DDS::StatusMask mask)=0;
            virtual DDS::ReturnCode_t delete_subscriber(dds::sub::Subscriber_ptr subscriber)=0;
            virtual dds::topic::Topic_ptr create_topic(const std::string &topic_name, const std::string &type_name,
                TopicQos &topic_qos,
                dds::topic::TopicListener *pListener=NULL, DDS::StatusMask mask=DDS::INCONSISTENT_TOPIC_STATUS)=0;
			virtual DDS::ReturnCode_t registerType(TopicDataType* type) = 0;
			virtual DDS::ReturnCode_t unregisterType(const char* typeName) = 0;
            virtual DDS::ReturnCode_t delete_topic(dds::topic::Topic_ptr topic)=0;
            virtual dds::topic::ContentFilteredTopic_ptr create_contentfilteredtopic(std::string &_name,
              dds::topic::Topic_ptr _related_topic,std::string &_filter_expression,StringSeq &_expression)=0;
            virtual DDS::ReturnCode_t delete_contentfilteredtopic(dds::topic::ContentFilteredTopic_ptr _contentFilterTopic)=0;
            virtual dds::topic::MultiTopic_ptr create_multitopic(std::string &_name,std::string &_type_name,
             std::string &_subscription_expression,StringSeq &_expression)=0;
            virtual DDS::ReturnCode_t delete_multitopic(dds::topic::MultiTopic_ptr _multitopic)=0;
            virtual dds::topic::Topic_ptr find_topic(const std::string &_topic_name)=0;
            virtual dds::topic::TopicDescription lookup_topicdescription(std::string &_name)=0;
            virtual dds::sub::Subscriber_ptr get_builtin_subscriber()=0;
            virtual DDS::ReturnCode_t ignore_participant(DDS::InstanceHandle_t _handle)=0;
            virtual DDS::ReturnCode_t ignore_topic(DDS::InstanceHandle_t _handle)=0;
            virtual DDS::ReturnCode_t ignore_publication(DDS::InstanceHandle_t _handle)=0;
            virtual DDS::ReturnCode_t ignore_subscription(DDS::InstanceHandle_t _handle)=0;
            virtual DDS::DomainId_t get_domain_id()=0;
            virtual DDS::ReturnCode_t delete_contained_entities()=0;
            virtual DDS::ReturnCode_t assert_liveliness()=0;
            virtual DDS::ReturnCode_t set_default_publisher_qos(PublisherQos &qosPolicy)=0;
            virtual DDS::ReturnCode_t get_default_publisher_qos(PublisherQos &qosPolicy)=0;
            virtual DDS::ReturnCode_t set_default_subscriber_qos(SubscriberQos &qosPolicy)=0;
            virtual DDS::ReturnCode_t get_default_subscriber_qos(SubscriberQos &qosPolicy)=0;
            virtual DDS::ReturnCode_t set_default_topic_qos(TopicQos &qosPolicy)=0;
            virtual DDS::ReturnCode_t get_default_topic_qos(TopicQos &qosPolicy)=0;
            virtual DDS::ReturnCode_t get_discovered_participants(HandleSeq &_hanldes)=0;
            virtual DDS::ReturnCode_t get_discovered_participant_data(gstone::ParticipantBuiltinTopicData &_data, DDS::InstanceHandle_t _handle)=0;
            virtual DDS::ReturnCode_t get_discovered_topics(DDS::InstanceHandle_t _handle)=0;
            virtual DDS::ReturnCode_t get_discovered_topic_data(gstone::TopicBuiltinTopicData &_data, DDS::InstanceHandle_t _handle)=0;
            virtual DDS::GSTONE_BOOLEAN contains_entity(DDS::InstanceHandle_t _handle)=0;
            virtual DDS::ReturnCode_t get_current_time(DDS::Time_t &_current_time)=0;
        protected:
            virtual ~DomainParticipant(){}
    };
}
}

__GS_DDS4CPP_END_DECLS

#endif /*__GSTONE_DOMAINPARTICIPANT_API_H*/
