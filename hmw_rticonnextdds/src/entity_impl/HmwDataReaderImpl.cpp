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

#include "hmw_rticonnextdds/entity_impl/HmwDataReaderImpl.hpp"

DDS_ReturnCode_t Rti_T_DataReader::read_or_take_next_sample_untypedI_impl(
    void* received_data, DDS_SampleInfo& sample_info, bool take)
{
	return read_or_take_next_sample_untypedI(received_data, sample_info, take);
}

DDS_ReturnCode_t Rti_T_DataReader::read_or_take_instance_untypedI_impl(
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
    bool take)
{
    return read_or_take_instance_untypedI(
        is_loan, 
        received_data, 
        data_count, 
        info_seq,
        data_seq_len,
        data_seq_max_len, 
        data_seq_has_ownership,
        data_seq_contiguous_buffer_for_copy,
        data_size,
        max_samples, 
        a_handle, 
        topic_query_guid,
        sample_states,
        view_states, 
        instance_states, 
        take);
}

HmwDataReaderImpl::HmwDataReaderImpl(Rti_T_DataReader *rit_reader,
                                     DataReaderListenerImpl* listener)
{
    this->rti_reader_ = rit_reader;
    this->listener_ = listener;
    if (listener_)
        listener_->ref_count_.Increase();
}

HmwDataReaderImpl::~HmwDataReaderImpl()
{
    if (this->listener_)
        this->listener_->ref_count_.Decrease();
}

Rti_T_DataReader* HmwDataReaderImpl::RtiDataReader()
{
    return this->rti_reader_;
}
