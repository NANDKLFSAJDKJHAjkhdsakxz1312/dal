/**
*Author: zz
*Date: 2020/12/13
*Desc: 
*/
#ifndef __GSTONE_DOMAINPARTICIPANTLISTENER_API_H
#define __GSTONE_DOMAINPARTICIPANTLISTENER_API_H

#include "../pub/PublisherListener.h"
#include "../sub/SubscriberListener.h"
#include "../topic/TopicListener.h"
#include "../xtypes/TypeObject.h"
#include "../xtypes/TypeIdentifier.h"
#include "../xtypes/DynamicType.h"
#include "gs_dds_def.h"

__GS_DDS4CPP_BEGIN_DECLS

namespace dds
{
namespace domain
{
    class DomainParticipant;
    class GS_DDS4CPP_API DomainParticipantListener: 
        virtual public dds::pub::PublisherListener,
        virtual public dds::sub::SubscriberListener,
        virtual public dds::topic::TopicListener
    {

        public:
            virtual void on_type_discovery(DomainParticipant * dp
            , std::string&  topic_name
            , dds::xtypes::TypeIdentifier * id
            , dds::xtypes::TypeObject * object
            , dds::xtypes::DynamicType_ptr dynamic_type);
        public:
            DomainParticipantListener(){};
            ~DomainParticipantListener(){};
            virtual void on_participant_matched(dds::domain::DomainParticipant_ptr participant, dds::domain::RemoteParticipantInfo &remoteInfo){}

    };
}
}

__GS_DDS4CPP_END_DECLS

#endif /*__GSTONE_DOMAINPARTICIPANTLISTENER_API_H*/
