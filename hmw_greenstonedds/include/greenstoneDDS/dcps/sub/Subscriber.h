/**
*Author: zz
*Date: 2020/12/13
*Desc: 
*/
#ifndef __GSTONE_SUBSCRIBER_API_H
#define __GSTONE_SUBSCRIBER_API_H

#include "../core/Entity.h"
#include "../core/Listener.h"
#include "../core/CoreTypes.h"
#include "../core/ForwardDeclaration.h"
#include "SubscriberListener.h"
#include "DataReader.h"
#include "DataReaderQos.h"
#include "../topic/TopicQos.h"
#include "SubscriberQos.h"
#include "gs_dds_def.h"

__GS_DDS4CPP_BEGIN_DECLS

namespace dds
{
namespace sub
{

    class GS_DDS4CPP_API Subscriber: public dds::core::Entity
    {
        public:
            typedef dds::sub::SubscriberQos SubscriberQos;
            typedef dds::sub::DataReaderQos DataReaderQos;
            typedef dds::topic::TopicQos TopicQos;
        public:
            virtual DDS::ReturnCode_t set_qos(const SubscriberQos &qos)=0;
            virtual DDS::ReturnCode_t get_qos(SubscriberQos &qos)=0;
            virtual dds::sub::DataReader_ptr create_datareader(dds::topic::TopicDescription_ptr topic,DataReaderQos &qos,dds::sub::DataReaderListener *pListener, DDS::StatusMask mask)=0;
            virtual DDS::ReturnCode_t delete_datareader(dds::sub::DataReader_ptr datareader)=0;
            virtual dds::sub::DataReader_ptr lookup_datareader(std::string &_topic_name)=0;
            virtual DDS::ReturnCode_t begin_access()=0;
            virtual DDS::ReturnCode_t end_access()=0;
            virtual DDS::ReturnCode_t get_datareaders()=0;
            virtual DDS::ReturnCode_t notify_datareaders()=0;
            virtual dds::domain::DomainParticipant_ptr get_participant()=0;
            virtual DDS::ReturnCode_t delete_contained_entities()=0;
            virtual DDS::ReturnCode_t set_default_datareader_qos(DataReaderQos &_qos)=0;
            virtual DDS::ReturnCode_t get_default_datareader_qos(DataReaderQos &_qos)=0;
            virtual DDS::ReturnCode_t copy_from_topic_qos(DataReaderQos &_datareader_qos,TopicQos &_topic_qos)=0;

        protected:
            virtual ~Subscriber(){}

    };
}
}

__GS_DDS4CPP_END_DECLS

#endif /*__GSTONE_SUBSCRIBER_API_H*/
