/**
*Author: zz
*Date: 2020/12/13
*Desc: 
*/
#ifndef __GSTONE_DATAREADER_API_H
#define __GSTONE_DATAREADER_API_H

#include "../core/Entity.h"
#include "../core/Status.h"
#include "DataReaderListener.h"
#include "../core/ForwardDeclaration.h"
#include "../core/StatusCondition.h"
#include "core/ReadCondition.h"
#include "core/QueryCondition.h"
#include "../core/CoreTypes.h"
#include "../topic/TopicDescription.h"
#include "DataReaderQos.h"
#include "gs_dds_def.h"
#include "topic/PublicationBuiltinTopicData.h"
#include "LoanableTypeData.h"
#include "SamplesCollectionBase.h"
#include <mutex>

__GS_DDS4CPP_BEGIN_DECLS

namespace dds
{
namespace sub
{
    class GS_DDS4CPP_API DataReader: public dds::core::Entity
    {
        public:
            typedef dds::core::SampleInfoSeq SampleInfoSeq;
            typedef dds::core::HandleSeq HandleSeq;
            typedef dds::sub::DataReaderQos DataReaderQos;
        protected:
            virtual DDS::ReturnCode_t take_samples(std::vector<dds::sub::LoanableData*>&, dds::core::SampleInfoSeq&, size_t sample_limit) = 0;
        public:
            //data operation information for applicaton
            virtual const DDS::GSTONE_UINT64 get_unread_cache_count() = 0;
            virtual const DDS::GSTONE_UINT64 get_untaken_cache_count() = 0;
            virtual DDS::ReturnCode_t set_qos(const DataReaderQos &qos)=0;
            virtual DDS::ReturnCode_t get_qos(DataReaderQos &qos)=0;
            virtual DDS::ReturnCode_t read(void *pData, SampleInfoSeq &_sample_info,
                DDS::GSTONE_INT32 _max_samples,
                DDS::SampleStateMask _sample_state,
                DDS::ViewStateMask _view_state,
                DDS::InstanceStateMask _instance_state)=0;
            virtual DDS::ReturnCode_t take(void *pData, SampleInfoSeq &_sample_info,
                DDS::GSTONE_INT32 _max_samples,
                DDS::SampleStateMask _sample_state,
                DDS::ViewStateMask _view_state,
                DDS::InstanceStateMask _instance_state)=0;
            virtual DDS::ReturnCode_t take(
                dds::sub::SamplesCollectionBase& data_values,
                dds::core::SampleInfoSeq &sample_infos,
                DDS::GSTONE_UINT64 max_samples = DDS::GSTONE_UINT64(UINT64_MAX),
                DDS::SampleStateMask sample_state = DDS::SampleStateMask(1),
                DDS::ViewStateMask view_state = DDS::ViewStateKind::NEW_VIEW_STATE,
                DDS::InstanceStateMask instance_state = DDS::InstanceStateKind::ALIVE_INSTANCE_STATE) = 0;
            virtual DDS::ReturnCode_t read_w_condition(void *pData, SampleInfoSeq &_sample_info,
                DDS::GSTONE_INT32 _max_samples,
                dds::core::ReadCondition_ptr readCondition)=0;
            virtual DDS::ReturnCode_t take_w_condition(void *pData, SampleInfoSeq &_sample_info,
                DDS::GSTONE_INT32 _max_samples,
                dds::core::ReadCondition_ptr readCondition)=0;
            virtual DDS::ReturnCode_t read_next_sample(void *_data,DDS::SampleInfo &_sampleInfo)=0;
            virtual DDS::ReturnCode_t take_next_sample(void *_data,DDS::SampleInfo &_sampleInfo)=0;
			virtual DDS::ReturnCode_t take_next_sample(dds::sub::LoanableData &_data, DDS::SampleInfo &_sampleInfo) = 0;
            virtual DDS::ReturnCode_t read_instance(void *pData, SampleInfoSeq &_sample_info,
                DDS::GSTONE_INT32 _max_samples,
                DDS::InstanceHandle_t _handle,
                DDS::SampleStateMask _sample_state,
                DDS::ViewStateMask _view_state,
                DDS::InstanceStateMask _instance_state)=0;
            virtual DDS::ReturnCode_t take_instance(void *pData, SampleInfoSeq &_sample_info,
                DDS::GSTONE_INT32 _max_samples,
                DDS::InstanceHandle_t _handle,
                DDS::SampleStateMask _sample_state,
                DDS::ViewStateMask _view_state,
                DDS::InstanceStateMask _instance_state)=0;
            virtual DDS::ReturnCode_t read_next_instance(void *pData, SampleInfoSeq &_sample_info,
                DDS::GSTONE_INT32 _max_samples,
                DDS::InstanceHandle_t _previous_handle,
                DDS::SampleStateMask _sample_state,
                DDS::ViewStateMask _view_state,
                DDS::InstanceStateMask _instance_state)=0;
            virtual DDS::ReturnCode_t take_next_instance(void *pData, SampleInfoSeq &_sample_info,
                DDS::GSTONE_INT32 _max_samples,
                DDS::InstanceHandle_t _previous_handle,
                DDS::SampleStateMask _sample_state,
                DDS::ViewStateMask _view_state,
                DDS::InstanceStateMask _instance_state)=0;
            virtual DDS::ReturnCode_t read_next_instance_w_condition(void *_data, SampleInfoSeq &_sample_info,
                DDS::GSTONE_INT32 _max_samples,
                DDS::InstanceHandle_t _previous_handle,
                dds::core::ReadCondition_ptr _condition)=0;
            virtual DDS::ReturnCode_t take_next_instance_w_condition(void *_data, SampleInfoSeq &_sample_info,
                DDS::GSTONE_INT32 _max_samples,
                DDS::InstanceHandle_t _previous_handle,
                dds::core::ReadCondition_ptr _condition)=0;
			virtual DDS::ReturnCode_t return_loan(dds::sub::LoanableData &_data, SampleInfoSeq &_sample_info) = 0;
            virtual DDS::ReturnCode_t get_key_value(void *_data, DDS::InstanceHandle_t _handle)=0;
            virtual DDS::InstanceHandle_t lookup_instance(void *_data)=0;
            virtual dds::core::ReadCondition_ptr create_readcondition(DDS::SampleStateMask sample_states,
                DDS::ViewStateMask view_states,
                DDS::InstanceStateMask instance_states)=0;
            virtual DDS::ReturnCode_t delete_readcondition(dds::core::ReadCondition_ptr condition)=0;
            virtual dds::core::QueryCondition_ptr create_querycondition(DDS::SampleStateMask sample_states,
                DDS::ViewStateMask view_states,
                DDS::InstanceStateMask instance_state,
                std::string &query_expression,
                dds::core::StringSeq &query_parameter)=0;
            virtual DDS::ReturnCode_t get_sample_rejected_status(dds::core::status::SampleRejectedStatus &status)=0;
            virtual DDS::ReturnCode_t get_liveliness_changed_status(dds::core::status::LivelinessChangedStatus &status)=0;
            virtual DDS::ReturnCode_t get_requested_deadline_missed_status(dds::core::status::RequestedDeadlineMissedStatus &status)=0;
            virtual DDS::ReturnCode_t get_requested_incompatible_qos_status(dds::core::status::RequestedIncompatibleQosStatus &status)=0;
            virtual DDS::ReturnCode_t get_sample_lost_status(dds::core::status::SampleLostStatus &status)=0;
            virtual DDS::ReturnCode_t get_subscription_matched_status(dds::core::status::SubscriptionMatchedStatus &status)=0;
            virtual dds::topic::TopicDescription get_topicdescription()=0;
            virtual dds::sub::Subscriber_ptr get_susbcriber()=0;
            virtual DDS::ReturnCode_t delete_contained_entities()=0;
            virtual DDS::ReturnCode_t wait_for_historical_data(Duration_t _duration)=0;
            virtual DDS::ReturnCode_t get_matched_publication_data(gstone::PublicationBuiltinTopicData &_data, DDS::InstanceHandle_t _handle)=0;
            virtual DDS::ReturnCode_t get_matched_publications(HandleSeq &_hanldes)=0;
            virtual DDS::ReturnCode_t getLostPacketStatistic(const DDS::InstanceHandle_t &handle, dds::core::status::LostPacketStatisticInfo &info) = 0;
            virtual DDS::ReturnCode_t getLostPacketCount(int &count) = 0;

        protected:
            virtual ~DataReader(){}

			void set_loanable_data_ptr(dds::sub::LoanableData &_data, void *ptr)
			{
				_data.ptr = ptr;
			}
			void* get_loanable_data_ptr(dds::sub::LoanableData &_data)
			{
				return _data.ptr;
			}
			void* get_loanable_user_data_ptr(dds::sub::LoanableData &_data)
			{
				return _data.get_user_data_ptr();
			}

        public:
            //unit test
            virtual void unit_test(DDS::GSTONE_INT32 command, void *pData=NULL)=0;
        
        private:
            std::mutex cacheLock;
    };
}
}

__GS_DDS4CPP_END_DECLS

#endif /*__GSTONE_DATAREADER_API_H*/
