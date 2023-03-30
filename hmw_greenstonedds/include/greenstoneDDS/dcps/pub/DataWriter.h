/**
*Author: zz
*Date: 2020/12/13
*Desc: 
*/
#ifndef __GSTONE_DATAWRITER_API_H
#define __GSTONE_DATAWRITER_API_H

#include "../core/Entity.h"
#include "../core/Status.h"
#include "../topic/Topic.h"
#include "../core/ForwardDeclaration.h"
#include "../core/CoreTypes.h"
#include "DataWriterQos.h"
#include "gs_dds_def.h"
#include "topic/SubscriptionBuiltinTopicData.h"

__GS_DDS4CPP_BEGIN_DECLS

namespace dds
{
namespace pub
{

    class GS_DDS4CPP_API DataWriter: public dds::core::Entity
    {
        public:
            typedef dds::core::HandleSeq HandleSeq;
            typedef dds::pub::DataWriterQos DataWriterQos;

        public:
            //interface
            virtual DDS::ReturnCode_t set_qos(const DataWriterQos &qos)=0;
            virtual DDS::ReturnCode_t get_qos(DataWriterQos &qos)=0;
            virtual DDS::InstanceHandle_t register_instance(void *_data)=0;
            virtual DDS::InstanceHandle_t register_instance_w_timestamp(void *_data)=0;
            virtual DDS::ReturnCode_t unregister_instance(void *_data, DDS::InstanceHandle_t _handle)=0;
            virtual DDS::ReturnCode_t unregister_instance_w_timestamp(void *_data, DDS::InstanceHandle_t _handle, DDS::Time_t _timestamp)=0;
            virtual DDS::ReturnCode_t get_key_value(void *_data, DDS::InstanceHandle_t _handle)=0;
            virtual DDS::InstanceHandle_t lookup_instance(void *_data)=0;
            virtual DDS::ReturnCode_t write(void *pData, DDS::InstanceHandle_t handle)=0;
            virtual DDS::ReturnCode_t write_w_timestamp(void *_data, DDS::InstanceHandle_t _handle,DDS::Time_t _timestamp)=0;
			virtual DDS::ReturnCode_t loan_sample(void* &sample, DDS::GSTONE_UINT32 size) = 0;
			virtual DDS::ReturnCode_t return_loan(void* &sample) = 0;
            virtual DDS::ReturnCode_t dispose(void *_data, DDS::InstanceHandle_t _handle=DDS::HANDLE_NIL)=0;
            virtual DDS::ReturnCode_t dispose_w_timestamp(void *_data, DDS::InstanceHandle_t _handle,DDS::Time_t _timestamp)=0;
            virtual DDS::ReturnCode_t wait_for_acknowledgements(Duration_t _max_wait)=0;
            virtual DDS::ReturnCode_t get_liveliness_lost_status(dds::core::status::LivelinessLostStatus &status)=0;
            virtual DDS::ReturnCode_t get_offered_dealline_missed_status(dds::core::status::OfferedDeadlineMissedStatus &status)=0;
            virtual DDS::ReturnCode_t get_offered_incompatible_qos_status(dds::core::status::OfferedIncompatibleQosStatus &status)=0;
            virtual DDS::ReturnCode_t get_publication_matched_status(dds::core::status::PublicationMatchedStatus &status)=0;
            virtual dds::topic::Topic_ptr get_topic()=0;
            virtual dds::pub::Publisher_ptr get_publisher()=0;
            virtual DDS::ReturnCode_t assert_liveliness()=0;
            virtual DDS::ReturnCode_t get_matched_subscription_data(gstone::SubscriptionBuiltinTopicData &_data, DDS::InstanceHandle_t _handle)=0;
            virtual DDS::ReturnCode_t get_matched_subscriptions(HandleSeq &_handles)=0;

        protected:
            virtual ~DataWriter(){}

    };
}
}

__GS_DDS4CPP_END_DECLS

#endif /*__GSTONE_DATAWRITER_API_H*/
