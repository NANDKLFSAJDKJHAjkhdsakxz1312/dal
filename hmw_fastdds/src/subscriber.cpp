/*
  © 2022 BLACK SESAME TECHNOLOGIES
 All rights reserved.
 (This product is licensed to: [Hanhai-ADSP Autonomous Driving Solution Platform]
 This computer software is protected by copyright law and international treaties.
 Use, reproduction, or distribution of this software is subject to the license agreement between you and Black Sesame Technologies.  
 Unauthorized reproduction or distribution of this program, or any portion of it, may result in severe civil and criminal penalties and will be prosecuted to the maximum extent possible under the law.
*/

#include <iostream>

#include "hmw/allocator.h"
#include "hmw/subscriber.h"
#include "hmw_fastdds/status_convert.h"
#include "hmw_fastdds/statusmask_convert.h"
#include "hmw_fastdds/ret_type_convert.h"
#include "hmw_fastdds/qos_convert.h"
#include "hmw_fastdds/ret_type_convert.h"
#include "hmw_fastdds/data_convert.h"
#include "hmw_fastdds/sample_info_convert.h"

#include <fastdds/dds/domain/DomainParticipant.hpp>
#include <fastdds/dds/subscriber/Subscriber.hpp>
#include <fastdds/dds/subscriber/DataReader.hpp>
#include <fastdds/dds/subscriber/DataReaderListener.hpp>

using namespace eprosima::fastdds::dds;

// DATAREADER
class DataReaderListenerImpl : public DataReaderListener
{
public:
    DataReaderListenerImpl() {}

    DataReaderListenerImpl(hmw_datareader_listener_callbacks_t callbacks):
        callbacks_(callbacks) {}

    ~DataReaderListenerImpl() override {}

    void on_sample_lost(
        DataReader* reader,
        const SampleLostStatus& status) override {
            if (callbacks_.on_sample_lost == nullptr) 
                return;
            hmw_datareader_t hmw_reader;
            hmw_sample_lost_status_t hmw_status;
            hmw_reader.handle_ = static_cast<void *>(reader);
            if (!hmw_convert_sample_lost_status_from_fastdds_to_hmw(
                &status, &hmw_status))
                return;
            (callbacks_.on_sample_lost)(&hmw_reader, &hmw_status); 
        }
    void on_data_available(
        DataReader* reader) {
            if (callbacks_.on_data_available == nullptr) 
                return;
            hmw_datareader_t hmw_reader;
            hmw_reader.handle_ = static_cast<void *>(reader);
            (callbacks_.on_data_available)(&hmw_reader);
        }
    void on_sample_rejected(
        DataReader* reader,
        const SampleRejectedStatus& status) override {
            if (callbacks_.on_sample_rejected == nullptr) 
                return;
            hmw_datareader_t hmw_reader;
            hmw_sample_rejected_status_t hmw_status;
            hmw_reader.handle_ = static_cast<void *>(reader);
            if (!hmw_convert_sample_rejected_status_from_fastdds_to_hmw(
                &status, &hmw_status))
                return;
            (callbacks_.on_sample_rejected)(&hmw_reader, &hmw_status);
        }
    void on_liveliness_changed(
        DataReader* reader,
        const LivelinessChangedStatus& status) override {
            if (callbacks_.on_liveliness_changed == nullptr) 
                return;
            hmw_datareader_t hmw_reader;
            hmw_liveliness_changed_status_t hmw_status;
            hmw_reader.handle_ = static_cast<void *>(reader);
            if (!hmw_convert_liveliness_changed_status_from_fastdds_to_hmw(
                &status, &hmw_status))
                return;
            (callbacks_.on_liveliness_changed)(&hmw_reader, &hmw_status);
        }
    void on_requested_deadline_missed(
            DataReader* reader,
            const DeadlineMissedStatus& status) override {
                if (callbacks_.on_requested_deadline_missed == nullptr) 
                    return;
                hmw_datareader_t hmw_reader;
                hmw_requested_deadline_missed_status_t hmw_status;
                hmw_reader.handle_ = static_cast<void *>(reader);
                if (!hmw_convert_requested_deadline_missed_status_from_fastdds_to_hmw(
                    &status, &hmw_status))
                    return;
                (callbacks_.on_requested_deadline_missed)(&hmw_reader, &hmw_status);    
            }
    void on_requested_incompatible_qos(
        DataReader* reader,
        const RequestedIncompatibleQosStatus& status) override {
            if (callbacks_.on_requested_incompatible_qos == nullptr) 
                return;
            hmw_datareader_t hmw_reader;
            hmw_requested_incompatible_qos_status_t hmw_status;
            hmw_reader.handle_ = static_cast<void *>(reader);
            if (!hmw_convert_requested_incompatible_qos_status_from_fastdds_to_hmw(
                &status, &hmw_status))
                return;
            (callbacks_.on_requested_incompatible_qos)(&hmw_reader, &hmw_status);
        }
    void on_subscription_matched(
        DataReader* reader,
        const SubscriptionMatchedStatus& info) override {
            if (callbacks_.on_subscription_matched == nullptr) 
                return;
            hmw_datareader_t hmw_reader;
            hmw_subscription_matched_status_t hmw_status;
            hmw_reader.handle_ = static_cast<void *>(reader);
            if (!hmw_convert_subscription_matched_status_from_fastdds_to_hmw(
                &info, &hmw_status))
                return;
            (callbacks_.on_subscription_matched)(&hmw_reader, &hmw_status);
        }

private:
    hmw_datareader_listener_callbacks_t callbacks_;
};

hmw_datareader_listener_t *
hmw_create_datareader_listener(hmw_datareader_listener_callbacks_t * callbacks)
{
    hmw_datareader_listener_t * listener = hmw_datareader_listener_allocate();
    listener->handle_ = (void *)(new DataReaderListenerImpl(*callbacks));
    return listener;
}

void hmw_delete_datareader_listener(hmw_datareader_listener_t * listener)
{
    delete((hmw_datareader_listener_t *)listener->handle_);
    hmw_datareader_listener_free(listener);
}

hmw_datareader_t * hmw_subscriber_create_datareader(
    hmw_subscriber_t * sub,
    hmw_topic_description_t * topic_desc,
    hmw_datareader_qos_t * qos,
    hmw_datareader_listener_t * listener,
    hmw_status_mask_t mask)
{
    hmw_ret_t ret = HMW_RETCODE_OK;
    hmw_datareader_t * datareader = hmw_datareader_allocate();

    DataReaderQos f_qos;
    ret = hmw_convert_datareader_qos_from_hmw_to_fastdds(qos, &f_qos);
    if (HMW_RETCODE_OK != ret) {
        return nullptr;
    }

    StatusMask f_mask;
    ret = hmw_convert_statusmask_from_hmw_to_fastdds(mask, &f_mask);
    if (HMW_RETCODE_OK != ret) {
        return nullptr;
    }

    DataReaderListener * frl = listener ? (DataReaderListener *)listener->handle_ : nullptr;
    datareader->handle_ = ((Subscriber *)(sub->handle_))->create_datareader(
        (Topic *)(topic_desc->handle_), f_qos, frl, f_mask);
    
    return datareader;
}

hmw_ret_t hmw_subscriber_delete_datareader(
    hmw_subscriber_t * sub,
    hmw_datareader_t * reader)
{
    ReturnCode_t fret = ((Subscriber *)(sub->handle_))->delete_datareader(
        (DataReader *)(reader->handle_));

    hmw_ret_t hret = hmw_convert_ret_from_fastdds_to_hmw(fret);
    if (HMW_RETCODE_OK != hret)
        return hret;

    hmw_datareader_free(reader);
    return HMW_RETCODE_OK; 
}

hmw_ret_t hmw_datareader_read_next_sample(
    hmw_datareader_t * reader,
    Data data_value,
    hmw_sample_info_t* sample_info) {
    DataReader* _reader = (DataReader*)reader->handle_;
    SampleInfo _info;

    void * _data = hmw_convert_data_from_hmw_to_fastdds(data_value);
    ReturnCode_t fret = _reader->read_next_sample(_data, &_info);
    if(ReturnCode_t::RETCODE_OK == fret) {
        return hmw_convert_sample_info(sample_info, &_info);
    }

    return hmw_convert_ret_from_fastdds_to_hmw(fret);                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                         
}
hmw_ret_t hmw_datareader_take_next_sample(
    hmw_datareader_t * reader,
    Data data_value,
    hmw_sample_info_t* sample_info){
    DataReader* _reader = (DataReader*)reader->handle_;
    SampleInfo _info;

    void * _data = hmw_convert_data_from_hmw_to_fastdds(data_value);
    ReturnCode_t fret = _reader->take_next_sample(_data, &_info);
    if(ReturnCode_t::RETCODE_OK == fret) {
        return hmw_convert_sample_info(sample_info, &_info);
    }

    return hmw_convert_ret_from_fastdds_to_hmw(fret); 
}
