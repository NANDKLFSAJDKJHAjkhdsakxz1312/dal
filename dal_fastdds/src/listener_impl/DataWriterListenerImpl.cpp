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

#include "dal_fastdds/listener_impl/DataWriterListenerImpl.hpp"
#include "dal_fastdds/entity_impl/DalDataWriterImpl.hpp"
#include "dal_fastdds/utils/log.hpp"
#include "dal_fastdds/utils/EntityMappingManager.hpp"

DataWriterListenerImpl::DataWriterListenerImpl(dal_datawriter_listener_callbacks_t callbacks)
    : callbacks_(callbacks)
{
}

DataWriterListenerImpl::~DataWriterListenerImpl() {}

void DataWriterListenerImpl::on_liveliness_lost(DataWriter* writer,
                                                const LivelinessLostStatus& status)
{
    if (callbacks_.on_liveliness_lost == nullptr)
        return;

    dal_datawriter_t* dal_writer = EntityMappingManager::GetInstance()->GetDataWriter(writer);
    if (!dal_writer) {
        LOG_ERROR() << "DataWriter on_liveliness_lost - GetDataWriter failed." << LOG_ENDL;
        return;
    }

    dal_liveliness_lost_status_t dal_status;
    StatusConverter::GetInstance()->ConvertLivelinessLostStatusFromFastddsToDal(&status,
                                                                                &dal_status);

    void* data = callbacks_.data_;
    (callbacks_.on_liveliness_lost)(dal_writer, &dal_status, data);
}

void DataWriterListenerImpl::on_offered_deadline_missed(DataWriter* writer,
                                                        const OfferedDeadlineMissedStatus& status)
{
    if (callbacks_.on_offered_deadline_missed == nullptr)
        return;

    dal_datawriter_t* dal_writer = EntityMappingManager::GetInstance()->GetDataWriter(writer);
    if (!dal_writer) {
        LOG_ERROR() << "DataWriter on_offered_deadline_missed - GetDataWriter failed." << LOG_ENDL;
        return;
    }

    dal_offered_deadline_missed_status_t dal_status;
    StatusConverter::GetInstance()->ConvertOfferedDeadlineMissedStatusFromFastddsToDal(&status,
                                                                                       &dal_status);

    void* data = callbacks_.data_;
    (callbacks_.on_offered_deadline_missed)(dal_writer, &dal_status, data);  
}

void DataWriterListenerImpl::on_offered_incompatible_qos(DataWriter* writer,
                                                         const OfferedIncompatibleQosStatus& status)
{
    if (callbacks_.on_offered_incompatible_qos == nullptr)
        return;

    dal_datawriter_t* dal_writer = EntityMappingManager::GetInstance()->GetDataWriter(writer);
    if (!dal_writer) {
        LOG_ERROR() << "DataWriter on_offered_incompatible_qos - GetDataWriter failed." << LOG_ENDL;
        return;
    }

    dal_offered_incompatible_qos_status_t dal_status;
    StatusConverter::GetInstance()->ConvertOfferedIncompatibleQosStatusFromFastddsToDal(
        &status, &dal_status);

    void* data = callbacks_.data_;
    (callbacks_.on_offered_incompatible_qos)(dal_writer, &dal_status, data);
}

void DataWriterListenerImpl::on_publication_matched(DataWriter* writer,
                                                    const PublicationMatchedStatus& info)
{
    if (callbacks_.on_publication_matched == nullptr)
        return;

    dal_datawriter_t* dal_writer = EntityMappingManager::GetInstance()->GetDataWriter(writer);
    if (!dal_writer) {
        LOG_ERROR() << "DataWriter on_publication_matched - GetDataWriter failed." << LOG_ENDL;
        return;
    }

    dal_publication_matched_status_t dal_status;
    StatusConverter::GetInstance()->ConvertPublicationMatchedStatusFromFastddsToDal(&info,
                                                                                    &dal_status);

    void* data = callbacks_.data_;
    (callbacks_.on_publication_matched)(dal_writer, &dal_status, data);
}
