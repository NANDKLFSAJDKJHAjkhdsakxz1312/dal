/**
*Author: zz
*Date: 2020/12/13
*Desc: 
*/
#ifndef __GSTONE_TOPIC_API_H
#define __GSTONE_TOPIC_API_H

#include "../core/Entity.h"
#include "../core/ForwardDeclaration.h"
#include "TopicListener.h"
#include "../core/Status.h"
#include "TopicQos.h"
#include "TopicDescription.h"
#include "gs_dds_def.h"

__GS_DDS4CPP_BEGIN_DECLS

namespace dds
{
namespace topic
{

    class GS_DDS4CPP_API Topic: public dds::core::Entity,public dds::topic::TopicDescription
    {
        public:
            typedef dds::topic::TopicQos TopicQos;
        public:
            virtual DDS::ReturnCode_t set_qos(const TopicQos &qos)=0;
            virtual DDS::ReturnCode_t get_qos(TopicQos &qos)=0;
            virtual DDS::ReturnCode_t get_inconsistent_topic_status(dds::core::status::InconsistentTopicStatus &status)=0;
            virtual const gstone::domain::DomainParticipantDelegate_ptr get_participant()=0;
        protected:
            virtual ~Topic(){}
    };
}
}

__GS_DDS4CPP_END_DECLS

#endif /*__GSTONE_TOPIC_API_H*/
