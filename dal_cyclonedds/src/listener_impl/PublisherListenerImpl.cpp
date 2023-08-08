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

#include "dal_cyclonedds/listener_impl/PublisherListenerImpl.hpp"
#include "dal_cyclonedds/entity_impl/DalDataWriterImpl.hpp"
#include "dal_cyclonedds/utils/log.hpp"

static void on_offered_deadline_missed_publisher(dds_entity_t writer, 
    const dds_offered_deadline_missed_status_t status, void* arg)
{
    dal_publisher_listener_callbacks_t *callbacks_ 
        = reinterpret_cast<dal_publisher_listener_callbacks_t*>(arg);
    if (callbacks_->on_offered_deadline_missed == nullptr)
        return;

    dal_datawriter_t dal_writer;
    dal_offered_deadline_missed_status_t dal_status;
    DalDataWriterImpl* writer_impl = new DalDataWriterImpl(writer, nullptr);
    if (!writer_impl) {
        LOG_ERROR() << "DalDataWriterImpl memory allocation failed." << LOG_ENDL;
        return;
    }
    dal_writer.handle_ = writer_impl;
    StatusConverter::GetInstance()->ConvertOfferedDeadlineMissedStatusFromCycloneddsToDal(&status,
                                                                                       &dal_status);

    void* data = callbacks_->data_;
    (callbacks_->on_offered_deadline_missed)(&dal_writer, &dal_status, data);
    delete writer_impl;
}

static void on_offered_incompatible_qos_publisher(dds_entity_t writer, 
    const dds_offered_incompatible_qos_status_t status, void* arg)
{
    dal_publisher_listener_callbacks_t *callbacks_ 
        = reinterpret_cast<dal_publisher_listener_callbacks_t*>(arg);
    if (callbacks_->on_offered_incompatible_qos == nullptr)
        return;
    dal_datawriter_t dal_writer;
    dal_offered_incompatible_qos_status_t dal_status;
    DalDataWriterImpl* writer_impl = new DalDataWriterImpl(writer, nullptr);
    if (!writer_impl) {
        LOG_ERROR() << "DalDataWriterImpl memory allocation failed." << LOG_ENDL;
        return;
    }
    dal_writer.handle_ = writer_impl;
    StatusConverter::GetInstance()->ConvertOfferedIncompatibleQosStatusFromCycloneddsToDal(
        &status, &dal_status);

    void* data = callbacks_->data_;
    (callbacks_->on_offered_incompatible_qos)(&dal_writer, &dal_status, data);
    delete writer_impl;
}

static void on_liveliness_lost_publisher(dds_entity_t writer, 
    const dds_liveliness_lost_status_t status, void* arg)
{
    dal_publisher_listener_callbacks_t *callbacks_ 
        = reinterpret_cast<dal_publisher_listener_callbacks_t*>(arg);
    if (callbacks_->on_liveliness_lost == nullptr)
        return;

    dal_datawriter_t dal_writer;
    dal_liveliness_lost_status_t dal_status;
    DalDataWriterImpl* writer_impl = new DalDataWriterImpl(writer, nullptr);
    if (!writer_impl) {
        LOG_ERROR() << "DalDataWriterImpl memory allocation failed." << LOG_ENDL;
        return;
    }
    dal_writer.handle_ = writer_impl;
    StatusConverter::GetInstance()->ConvertLivelinessLostStatusFromCycloneddsToDal(&status,
                                                                                &dal_status);

    void* data = callbacks_->data_;
    (callbacks_->on_liveliness_lost)(&dal_writer, &dal_status, data);
    delete writer_impl;
}

static void on_publication_matched_publisher(dds_entity_t writer, 
    const dds_publication_matched_status_t  status, void* arg)
{
    dal_publisher_listener_callbacks_t *callbacks_ 
        = reinterpret_cast<dal_publisher_listener_callbacks_t*>(arg);
    if (callbacks_->on_publication_matched == nullptr)
        return;

    dal_datawriter_t dal_writer;
    dal_publication_matched_status_t dal_status;
    DalDataWriterImpl* writer_impl = new DalDataWriterImpl(writer, nullptr);
    if (!writer_impl) {
        LOG_ERROR() << "DalDataWriterImpl memory allocation failed." << LOG_ENDL;
        return;
    }
    dal_writer.handle_ = writer_impl;
    StatusConverter::GetInstance()->ConvertPublicationMatchedStatusFromCycloneddsToDal(&status,
                                                                                    &dal_status);

    void* data = callbacks_->data_;
    (callbacks_->on_publication_matched)(&dal_writer, &dal_status, data);
    delete writer_impl;
}

PublisherListenerImpl::PublisherListenerImpl(dal_publisher_listener_callbacks_t callbacks)
    : callbacks_(callbacks) {}

PublisherListenerImpl::~PublisherListenerImpl()
{
    // c_listener release while participant is releasing.
}

dds_listener_t* PublisherListenerImpl::CycloneDDSListener()
{
    if (c_listener_ == nullptr) {
        c_listener_ = dds_create_listener(NULL);
    }
    dds_lset_offered_deadline_missed_arg(c_listener_, on_offered_deadline_missed_publisher, &callbacks_, true);
    dds_lset_offered_incompatible_qos_arg(c_listener_, on_offered_incompatible_qos_publisher, &callbacks_, true);
    dds_lset_liveliness_lost_arg(c_listener_, on_liveliness_lost_publisher, &callbacks_, true);
    dds_lset_publication_matched_arg(c_listener_, on_publication_matched_publisher, &callbacks_, true);
    return c_listener_;
}