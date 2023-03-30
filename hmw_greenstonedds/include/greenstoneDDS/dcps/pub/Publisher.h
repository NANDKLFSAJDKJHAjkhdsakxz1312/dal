/**
*Author: zz
*Date: 2020/12/13
*Desc: 
*/
#ifndef __GSTONE_TPUBLISHER_API_H
#define __GSTONE_TPUBLISHER_API_H

#include "../core/Entity.h"
#include "../core/Listener.h"
#include "../core/ForwardDeclaration.h"
#include "../core/CoreTypes.h"
#include "PublisherListener.h"
#include "DataWriter.h"
#include "DataWriterQos.h"
#include "../topic/TopicQos.h"
#include "PublisherQos.h"
#include "gs_dds_def.h"

__GS_DDS4CPP_BEGIN_DECLS

namespace dds
{
namespace pub
{
    class GS_DDS4CPP_API Publisher: public dds::core::Entity
    {
        public:
            typedef dds::pub::DataWriterQos DataWriterQos;
            typedef dds::topic::TopicQos TopicQos;
            typedef dds::pub::PublisherQos PublisherQos;
        public:
            //define interface
            virtual DDS::ReturnCode_t set_qos(const PublisherQos &qos)=0;
            virtual DDS::ReturnCode_t get_qos(PublisherQos &qos)=0;
            virtual dds::pub::DataWriter_ptr create_datawriter(dds::topic::Topic_ptr topic,
                DataWriterQos &qos,
                dds::pub::DataWriterListener *pListener, DDS::StatusMask mask)=0;
            virtual DDS::ReturnCode_t delete_datawriter(dds::pub::DataWriter_ptr datawriter)=0;
            virtual dds::pub::DataWriter_ptr lookup_datawriter(std::string &_topic_name)=0;
            virtual DDS::ReturnCode_t suspend_publications()=0;
            virtual DDS::ReturnCode_t resume_publications()=0;
            virtual DDS::ReturnCode_t begin_coherent_changes()=0;
            virtual DDS::ReturnCode_t end_coherent_changes()=0;
            virtual DDS::ReturnCode_t wait_for_acknowledgements()=0;
            virtual dds::domain::DomainParticipant_ptr get_participant()=0;
            virtual DDS::ReturnCode_t delete_contained_entities()=0;
            virtual DDS::ReturnCode_t set_default_datawriter_qos(DataWriterQos &_qos)=0;
            virtual DDS::ReturnCode_t get_default_datawriter_qos(DataWriterQos &_qos)=0;
            virtual DDS::ReturnCode_t copy_from_topic_qos(DataWriterQos &_datawriter_qos,TopicQos &_topic_qos)=0;
        public:
            virtual void unit_test(DDS::GSTONE_INT32 command, void *pData)=0;
        protected:
            virtual ~Publisher(){}
        
    };
}
}

__GS_DDS4CPP_END_DECLS

#endif /*__GSTONE_TPUBLISHER_API_H*/
