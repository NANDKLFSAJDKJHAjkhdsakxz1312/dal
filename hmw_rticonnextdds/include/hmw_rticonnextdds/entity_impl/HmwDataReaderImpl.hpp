/*
  © 2022 BLACK SESAME TECHNOLOGIES
 All rights reserved.
 (This product is licensed to: [Hanhai-ADSP Autonomous Driving Solution Platform]
 This computer software is protected by copyright law and international treaties.
 Use, reproduction, or distribution of this software is subject to the license agreement between you
 and Black Sesame Technologies. Unauthorized reproduction or distribution of this program, or any
 portion of it, may result in severe civil and criminal penalties and will be prosecuted to the
 maximum extent possible under the law.
*/

#ifndef _HMW_RTICONNEXTDDS_HMW_DATAREADER_IMPL_HPP_
#define _HMW_RTICONNEXTDDS_HMW_DATAREADER_IMPL_HPP_

#include "ndds/ndds_cpp.h"
#include "hmw/status.h"
#include "hmw_rticonnextdds/utils/ReferenceCount.hpp"
#include "hmw_rticonnextdds/listener_impl/DataReaderListenerImpl.hpp"

typedef struct DDS_SampleInfo DDS_SampleInfo;

class Rti_T_DataReader : public DDSDataReader
{
public:
    DDS_ReturnCode_t read_or_take_next_sample_untypedI_impl(
        void* received_data, DDS_SampleInfo& sample_info, bool take);
        
    DDS_ReturnCode_t read_or_take_instance_untypedI_impl(
        DDS_Boolean* is_loan,
        void*** received_data,
        int* data_count, DDS_SampleInfoSeq& info_seq,
        DDS_Long data_seq_len, DDS_Long data_seq_max_len,
        DDS_Boolean data_seq_has_ownership,
        void* data_seq_contiguous_buffer_for_copy,
        int data_size,
        DDS_Long max_samples,
        const DDS_InstanceHandle_t& a_handle,
        const DDS_GUID_t *topic_query_guid,
        DDS_SampleStateMask sample_states, DDS_ViewStateMask view_states,
        DDS_InstanceStateMask instance_states,
        bool take);
};

class HmwDataReaderImpl
{
public:
    explicit HmwDataReaderImpl(Rti_T_DataReader *rti_reader, DataReaderListenerImpl* listener);
    ~HmwDataReaderImpl();

    Rti_T_DataReader *RtiDataReader();
    Rti_T_DataReader *RtiDataReaderCondition();

private:
    DataReaderListenerImpl* listener_ = nullptr;
    Rti_T_DataReader *rti_reader_ = nullptr;
};

#endif  // _HMW_RTICONNEXTDDS_HMW_DATAREADER_IMPL_HPP_
