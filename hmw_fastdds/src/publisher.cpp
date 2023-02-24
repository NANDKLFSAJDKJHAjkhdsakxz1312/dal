/*
  © 2022 BLACK SESAME TECHNOLOGIES
 All rights reserved.
 (This product is licensed to: [Hanhai-ADSP Autonomous Driving Solution Platform]
 This computer software is protected by copyright law and international treaties.
 Use, reproduction, or distribution of this software is subject to the license agreement between you and Black Sesame Technologies.  
 Unauthorized reproduction or distribution of this program, or any portion of it, may result in severe civil and criminal penalties and will be prosecuted to the maximum extent possible under the law.
*/

#include "hmw/allocator.h"
#include "hmw/publisher.h"
#include "hmw_fastdds/status_convert.h"
#include "hmw_fastdds/statusmask_convert.h"
#include "hmw_fastdds/qos_convert.h"
#include "hmw_fastdds/ret_type_convert.h"
#include "hmw_fastdds/data_convert.h"
#include "hmw_fastdds/instance_handle_convert.h"

#include <fastdds/dds/publisher/Publisher.hpp>
#include <fastdds/dds/publisher/DataWriter.hpp>
#include <fastdds/dds/publisher/DataWriterListener.hpp>

using namespace eprosima::fastdds::dds;

const hmw_instance_handle_t HMW_HANDLE_NIL = {0, 0, 0, 0};

// DATAWRITER
class DataWriterListenerImpl : public DataWriterListener
{
public:
    DataWriterListenerImpl() {}

    DataWriterListenerImpl(hmw_datawriter_listener_callbacks_t callbacks):
        callbacks_(callbacks) {}

    ~DataWriterListenerImpl() override {}


    void on_liveliness_lost(
        DataWriter* writer,
        const LivelinessLostStatus& status) override {
            if (callbacks_.on_liveliness_lost == nullptr) 
                return;
            hmw_datawriter_t hmw_writer;
            hmw_liveliness_lost_status_t hmw_status;
            hmw_writer.handle_ = static_cast<void *>(writer);
            if (!hmw_convert_liveliness_lost_status_from_fastdds_to_hmw(
                &status, &hmw_status))
                return;
            (callbacks_.on_liveliness_lost)(&hmw_writer, &hmw_status);
        }
    void on_offered_deadline_missed(
        DataWriter* writer,
        const OfferedDeadlineMissedStatus& status) override {
            if (callbacks_.on_offered_deadline_missed == nullptr) 
                return;
            hmw_datawriter_t hmw_writer;
            hmw_offered_deadline_missed_status_t hmw_status;
            hmw_writer.handle_ = static_cast<void *>(writer);
            if (!hmw_convert_offered_deadline_missed_status_from_fastdds_to_hmw(
                &status, &hmw_status))
                return;
            (callbacks_.on_offered_deadline_missed)(&hmw_writer, &hmw_status);
        }
    void on_offered_incompatible_qos(
        DataWriter* writer,
        const OfferedIncompatibleQosStatus& status) override {
            if (callbacks_.on_offered_incompatible_qos == nullptr) 
                return;
            hmw_datawriter_t hmw_writer;
            hmw_offered_incompatible_qos_status_t hmw_status;
            hmw_writer.handle_ = static_cast<void *>(writer);
            if (!hmw_convert_offered_incompatible_qos_status_from_fastdds_to_hmw(
                &status, &hmw_status))
                return;
            (callbacks_.on_offered_incompatible_qos)(&hmw_writer, &hmw_status);
        }
    void on_publication_matched(
        DataWriter* writer,
        const PublicationMatchedStatus& info) override {
            if (callbacks_.on_publication_matched == nullptr) 
                return;
            hmw_datawriter_t hmw_writer;
            hmw_publication_matched_status_t hmw_status;
            hmw_writer.handle_ = static_cast<void *>(writer);
            if (!hmw_convert_publication_matched_status_from_fastdds_to_hmw(
                &info, &hmw_status))
                return;
            (callbacks_.on_publication_matched)(&hmw_writer, &hmw_status);
        }

private:
    hmw_datawriter_listener_callbacks_t callbacks_;
};

hmw_datawriter_listener_t *
hmw_create_datawriter_listener(hmw_datawriter_listener_callbacks_t * callbacks)
{
    hmw_datawriter_listener_t * listener = hmw_datawriter_listener_allocate();
    listener->handle_ = (void *)(new DataWriterListenerImpl(*callbacks));
    return listener;
}

void hmw_delete_datawriter_listener(hmw_datawriter_listener_t * listener)
{
    delete((hmw_datawriter_listener_t *)listener->handle_);
    hmw_datawriter_listener_free(listener);
}

hmw_datawriter_t * hmw_publisher_create_datawriter(
    hmw_publisher_t * pub,
    hmw_topic_t * topic, 
    hmw_datawriter_qos_t * qos,
    hmw_datawriter_listener_t * listener,
    hmw_status_mask_t mask)
{
    hmw_ret_t ret = HMW_RETCODE_OK;
    hmw_datawriter_t * datawriter = hmw_datawriter_allocate();

    DataWriterQos f_qos;
    ret = hmw_convert_datawriter_qos_from_hmw_to_fastdds(qos, &f_qos);
    if (HMW_RETCODE_OK != ret) {
        return nullptr;
    }
    
    StatusMask f_mask;
    ret = hmw_convert_statusmask_from_hmw_to_fastdds(mask, &f_mask);
    if (HMW_RETCODE_OK != ret) {
        return nullptr;
    }
    DataWriterListener* fwl = listener ? (DataWriterListener *)listener->handle_ : nullptr;
    datawriter->handle_ = ((Publisher *)(pub->handle_))->create_datawriter(
        (Topic *)(topic->handle_), f_qos, fwl, f_mask);
    
    return datawriter;
}

hmw_ret_t hmw_publisher_delete_datawriter(
    hmw_publisher_t * pub,
    hmw_datawriter_t * writer)
{
    ReturnCode_t fret = ((Publisher *)(pub->handle_))->delete_datawriter(
        (DataWriter *)(writer->handle_));
    
    hmw_ret_t hret = hmw_convert_ret_from_fastdds_to_hmw(fret);
    if (HMW_RETCODE_OK != hret)
        return hret;

    hmw_datawriter_free(writer);
    return HMW_RETCODE_OK; 
}

hmw_ret_t hmw_datawriter_write(
    hmw_datawriter_t * writer,
    Data instance_data,
    hmw_instance_handle_t handle = HMW_HANDLE_NIL)
{
    InstanceHandle_t f_handle;
    hmw_ret_t hret = hmw_convert_instance_handle_from_hmw_to_fastdds(&handle, &f_handle);
        if (HMW_RETCODE_OK != hret)
        return hret;
    void * _data = hmw_convert_data_from_hmw_to_fastdds(instance_data);
    ReturnCode_t fret = ((DataWriter *)writer->handle_)->write(_data);
    return hmw_convert_ret_from_fastdds_to_hmw(fret);
}