/*
 * Copyright 2024, Black Sesame Technologies
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#include "dal/allocator.h"
#include "dal/subscriber.h"
#include "dal/config_loader.h"
#include "dal_fastdds/converter/StatusConverter.hpp"
#include "dal_fastdds/converter/StatusMaskConverter.hpp"
#include "dal_fastdds/converter/RetTypeConverter.hpp"
#include "dal_fastdds/converter/QosConverter.hpp"
#include "dal_fastdds/converter/RetTypeConverter.hpp"
#include "dal_fastdds/converter/SampleInfoConverter.hpp"
#include "dal_fastdds/converter/GuidConverter.hpp"
#include "dal_fastdds/listener_impl/SubscriberListenerImpl.hpp"
#include "dal_fastdds/listener_impl/DataReaderListenerImpl.hpp"
#include "dal_fastdds/utils/log.hpp"
#include "dal_fastdds/utils/EntityGetter.hpp"
#include "dal_fastdds/utils/EntityMappingManager.hpp"
#include "dal_fastdds/config_manager/ConfigManager.hpp"
#include "dal_fastdds/dbh/DalDbhBestEffortReader.hpp"
#include "dal_fastdds/dbh/DalDbhReliableReader.hpp"
#include "dal_dmabufheap/DmaBufHeapTopicSelector.hpp"
#include "dal_fastrtps_shared_cpp/TypeSupport.hpp"
#include "dalidl_typesupport_fastrtps_cpp/message_type_support.h"

#include "fastdds/dds/core/StackAllocatedSequence.hpp"

using namespace eprosima::fastdds::dds;

// SUBSCRIBER
dal_subscriber_listener_t*
dal_create_subscriber_listener(dal_subscriber_listener_callbacks_t callbacks)
{
    dal_subscriber_listener_t* listener = dal_subscriber_listener_allocate();
    if (listener == nullptr) {
        return nullptr;
    }
    listener->handle_ = new SubscriberListenerImpl(callbacks);
    if (!listener->handle_) {
        LOG_ERROR() << "SubscriberListenerImpl memory allocation failed." << LOG_ENDL;
        dal_subscriber_listener_free(listener);
        return nullptr;
    }

    return listener;
}

dal_ret_t dal_delete_subscriber_listener(dal_subscriber_listener_t* listener)
{
    if (!listener || !listener->handle_) {
        LOG_ERROR_WITH_LOCATION() << "listener is invalid." << LOG_ENDL;
        return DAL_RETCODE_BAD_PARAMETER;
    }

    delete reinterpret_cast<SubscriberListenerImpl*>(listener->handle_);
    dal_subscriber_listener_free(listener);
    reinterpret_cast<dal_subscriber_listener_t*>(listener)->handle_ = nullptr;

    return DAL_RETCODE_OK;
}

dal_subscriber_t* dal_domain_participant_create_subscriber(dal_domain_participant_t* participant,
                                                           dal_subscriber_qos_t* qos,
                                                           dal_subscriber_listener_t* listener,
                                                           dal_status_mask_t mask)
{
    dal_ret_t ret = DAL_RETCODE_OK;

    DomainParticipant* f_participant = get_fastdds_domain_participant(participant);
    if (!f_participant) {
        LOG_ERROR_WITH_LOCATION() << "get fastdds domain participant failed." << LOG_ENDL;
        return nullptr;
    }

    dal_subscriber_t* d_sub = dal_subscriber_allocate();
    if (!d_sub) {
        LOG_ERROR_WITH_LOCATION() << "dal subscriber allocate failed." << LOG_ENDL;
        return nullptr;
    }

    SubscriberQos f_qos;
    ret = QosConverter::GetInstance()->ConvertSubscriberQosFromDalToFastdds(qos, &f_qos);
    if (DAL_RETCODE_OK != ret) {
        LOG_ERROR_WITH_LOCATION() << "convert subscriber qos failed." << LOG_ENDL;
        dal_subscriber_free(d_sub);
        return nullptr;
    }

    StatusMask f_mask;
    ret = StatusMaskConverter::GetInstance()->ConvertStatusMaskFromDalToFastdds(mask, &f_mask);
    if (DAL_RETCODE_OK != ret) {
        LOG_ERROR_WITH_LOCATION() << "convert subscriber statusmask failed." << LOG_ENDL;
        dal_subscriber_free(d_sub);
        return nullptr;
    }

    SubscriberListenerImpl* f_listener =
        listener ? reinterpret_cast<SubscriberListenerImpl*>(listener->handle_) : nullptr;

    auto f_sub = f_participant->create_subscriber(f_qos, f_listener, f_mask);
    if (!f_sub) {
        LOG_ERROR_WITH_LOCATION() << "create subscriber failed." << LOG_ENDL;
        dal_subscriber_free(d_sub);
        return nullptr;
    }

    EntityMappingAddSubscriber(f_sub, d_sub);

    DalSubscriberImpl* handle_ = new DalSubscriberImpl(f_sub, f_listener);
    handle_->SetFastddsDomainParticipant(f_participant);
    d_sub->handle_ = handle_;
    return d_sub;
}

dal_subscriber_t*
dal_domain_participant_create_subscriber_with_profile(dal_domain_participant_t* participant,
                                                      dal_subscriber_qos_t* qos,
                                                      const char* profile_name,
                                                      dal_subscriber_listener_t* listener,
                                                      dal_status_mask_t mask)
{
    if (!profile_name || strlen(profile_name) == 0) {
        return dal_domain_participant_create_subscriber(participant, qos, listener, mask);
    }

    dal_ret_t ret = DAL_RETCODE_OK;

    DomainParticipant* f_participant = get_fastdds_domain_participant(participant);
    if (!f_participant) {
        LOG_ERROR_WITH_LOCATION() << "get fastdds domain participant failed." << LOG_ENDL;
        return nullptr;
    }

    dal_subscriber_t* d_sub = dal_subscriber_allocate();
    if (!d_sub) {
        LOG_ERROR_WITH_LOCATION() << "dal subscriber allocate failed." << LOG_ENDL;
        return nullptr;
    }

    SubscriberQos f_qos;
    if (!ConfigManager::GetInstance()->getFastddsProfilePath().empty()) {
        try {
            f_participant->get_subscriber_qos_from_profile(profile_name, f_qos);
        }
        catch (...) {
            LOG_ERROR_WITH_LOCATION()
                << "subscriber qos profile[" << profile_name << "] in xml are not effective.";
            dal_subscriber_free(d_sub);
            return nullptr;
        }
    } else {
        ret = QosConverter::GetInstance()->ConvertSubscriberQosFromDalToFastdds(qos, &f_qos);
        if (DAL_RETCODE_OK != ret) {
            LOG_ERROR_WITH_LOCATION() << "convert subscriber qos failed." << LOG_ENDL;
            dal_subscriber_free(d_sub);
            return nullptr;
        }
    }

    StatusMask f_mask;
    ret = StatusMaskConverter::GetInstance()->ConvertStatusMaskFromDalToFastdds(mask, &f_mask);
    if (DAL_RETCODE_OK != ret) {
        LOG_ERROR_WITH_LOCATION() << "convert subscriber statusmask failed." << LOG_ENDL;
        dal_subscriber_free(d_sub);
        return nullptr;
    }

    SubscriberListenerImpl* f_listener =
        listener ? reinterpret_cast<SubscriberListenerImpl*>(listener->handle_) : nullptr;

    auto f_sub = f_participant->create_subscriber(f_qos, f_listener, f_mask);
    if (!f_sub) {
        LOG_ERROR_WITH_LOCATION() << "create subscriber failed." << LOG_ENDL;
        dal_subscriber_free(d_sub);
        return nullptr;
    }

    EntityMappingAddSubscriber(f_sub, d_sub);

    DalSubscriberImpl* handle_ = new DalSubscriberImpl(f_sub, f_listener);
    handle_->SetFastddsDomainParticipant(f_participant);
    d_sub->handle_ = handle_;
    return d_sub;
}

dal_ret_t dal_domain_participant_delete_subscriber(dal_domain_participant_t* participant,
                                                   dal_subscriber_t* sub)
{
    DomainParticipant* f_participant = get_fastdds_domain_participant(participant);
    if (!f_participant) {
        LOG_ERROR_WITH_LOCATION() << "get fastdds domain participant failed." << LOG_ENDL;
        return DAL_RETCODE_BAD_PARAMETER;
    }

    Subscriber* f_sub = get_fastdds_subscriber(sub);
    if (!f_sub) {
        LOG_ERROR_WITH_LOCATION() << "get fastdds subscriber failed." << LOG_ENDL;
        return DAL_RETCODE_BAD_PARAMETER;
    }

    ReturnCode_t f_ret = f_participant->delete_subscriber(f_sub);
    dal_ret_t d_ret = RetTypeConverter::GetInstance()->ConvertRetFromFastddsToDal(f_ret);
    if (DAL_RETCODE_OK != d_ret) {
        LOG_ERROR_WITH_LOCATION() << "delete subscriber failed." << d_ret << LOG_ENDL;
        return d_ret;
    }

    EntityMappingRemoveSubscriber(f_sub);

    DalSubscriberImpl* sub_impl = reinterpret_cast<DalSubscriberImpl*>(sub->handle_);
    delete sub_impl;
    dal_subscriber_free(sub);
    reinterpret_cast<dal_subscriber_t*>(sub)->handle_ = nullptr;

    return DAL_RETCODE_OK;
}

// DATAREADER
dal_datareader_listener_t*
dal_create_datareader_listener(dal_datareader_listener_callbacks_t callbacks)
{
    dal_datareader_listener_t* listener = dal_datareader_listener_allocate();
    if (listener == nullptr) {
        return nullptr;
    }
    listener->handle_ = (new DataReaderListenerImpl(callbacks));
    if (!listener->handle_) {
        LOG_ERROR() << "DataReaderListenerImpl memory allocation failed." << LOG_ENDL;
        dal_datareader_listener_free(listener);
        return nullptr;
    }

    return listener;
}

dal_ret_t dal_delete_datareader_listener(dal_datareader_listener_t* listener)
{
    if (!listener || !listener->handle_) {
        LOG_ERROR_WITH_LOCATION() << "listener is invalid." << LOG_ENDL;
        return DAL_RETCODE_BAD_PARAMETER;
    }

    delete reinterpret_cast<DataReaderListenerImpl*>(listener->handle_);
    dal_datareader_listener_free(listener);
    reinterpret_cast<dal_datareader_listener_t*>(listener)->handle_ = nullptr;

    return DAL_RETCODE_OK;
}

// static dal_datareader_t*
// dal_subscriber_create_datareader_dmabufheap(dal_subscriber_t* sub,
//                                             const void* ts,
//                                             const std::string& topic_name,
//                                             DataReaderQos& f_qos,
//                                             DataReaderListenerImpl* f_listener,
//                                             StatusMask& f_mask)
// {
//     DalDataReaderImpl* reader_handle_ = new DalDataReaderImpl(nullptr, nullptr);
//     DalSubscriberImpl* sub_handle_ = reinterpret_cast<DalSubscriberImpl*>(sub->handle_);
//     Subscriber* f_sub = get_fastdds_subscriber(sub);

//     if (f_qos.reliability().kind == BEST_EFFORT_RELIABILITY_QOS) {
//         reader_handle_->dbh_reader_ = new DalDbhBestEffortReader();
//     } else {
//         reader_handle_->dbh_reader_ = new DalDbhReliableReader();
//     }

//     reader_handle_->dbh_reader_->SetFastddsDomainParticipant(
//         sub_handle_->FastddsDomainParticipant());
//     reader_handle_->dbh_reader_->SetFastddsSubscriber(f_sub);
//     reader_handle_->dbh_reader_->SetDbhSendNotifyReaderListener(f_listener);
//     reader_handle_->dbh_reader_->SetDbhSendNotifyReaderQos(&f_qos);
//     reader_handle_->dbh_reader_->SetDbhSendNotifyReaderStatusMask(f_mask);
//     reader_handle_->dbh_reader_->SetTypeSupport(ts);
//     reader_handle_->dbh_reader_->SetOriginTopicName(topic_name);
//     if (!reader_handle_->dbh_reader_->CreateDbhBuiltinEntities()) {
//         LOG_ERROR_WITH_LOCATION() << "create dbh builtin entities failed." << LOG_ENDL;
//         // !TODO:1111
//         return nullptr;
//     }

//     reader_handle_->SetFastddsDataReader(reader_handle_->dbh_reader_->GetDbhSendNotifyReader());

//     // d_reader could be created in on_subscription_matched, check it first.
//     // EntityMappingAddDataReader(f_reader, d_reader);
//     dal_datareader_t* d_reader_tmp =
//         EntityMappingGetOrAddDataReader(reader_handle_->FastddsDataReader(), d_reader);
//     if (d_reader_tmp != d_reader) {
//         dal_datareader_free(d_reader);
//         d_reader_tmp->type_support_impl_ = topic_desc->type_support_impl_;
//         d_reader = d_reader_tmp;
//     }

//     d_reader->handle_ = reader_handle_;
//     return d_reader;
// }

dal_datareader_t* dal_subscriber_create_datareader(dal_subscriber_t* sub,
                                                   dal_topic_description_t* topic_desc,
                                                   dal_datareader_qos_t* qos,
                                                   dal_datareader_listener_t* listener,
                                                   dal_status_mask_t mask)
{
    dal_ret_t d_ret = DAL_RETCODE_OK;

    Subscriber* f_sub = get_fastdds_subscriber(sub);
    if (!f_sub) {
        LOG_ERROR_WITH_LOCATION() << "get fastdds subscriber failed." << LOG_ENDL;
        return nullptr;
    }

    auto f_topic = get_fastdds_topic_desc(topic_desc);
    if (!f_topic) {
        LOG_ERROR_WITH_LOCATION() << "get fastdds topic description failed." << LOG_ENDL;
        return nullptr;
    }

    dal_datareader_t* d_reader = dal_datareader_allocate();
    if (!d_reader) {
        LOG_ERROR_WITH_LOCATION() << "dal datareader allocate failed." << LOG_ENDL;
        return nullptr;
    }

    if (!topic_desc->type_support_impl_) {
        LOG_ERROR_WITH_LOCATION() << "topic description type support is nullptr." << LOG_ENDL;
        dal_datareader_free(d_reader);
        return nullptr;
    }
    d_reader->type_support_impl_ = topic_desc->type_support_impl_;

    DataReaderQos f_qos;
    d_ret = QosConverter::GetInstance()->ConvertDataReaderQosFromDalToFastdds(qos, &f_qos);
    if (DAL_RETCODE_OK != d_ret) {
        LOG_ERROR_WITH_LOCATION() << "convert datareader qos failed." << LOG_ENDL;
        dal_datareader_free(d_reader);
        return nullptr;
    }
    f_qos.endpoint().history_memory_policy =
        eprosima::fastrtps::rtps::MemoryManagementPolicy::PREALLOCATED_WITH_REALLOC_MEMORY_MODE;

    StatusMask f_mask;
    d_ret = StatusMaskConverter::GetInstance()->ConvertStatusMaskFromDalToFastdds(mask, &f_mask);
    if (DAL_RETCODE_OK != d_ret) {
        LOG_ERROR_WITH_LOCATION() << "convert datareader statusmask failed." << LOG_ENDL;
        dal_datareader_free(d_reader);
        return nullptr;
    }

    DataReaderListenerImpl* f_listener =
        listener ? reinterpret_cast<DataReaderListenerImpl*>(listener->handle_) : nullptr;

    using namespace dal_dmabufheap;

    DmaBufHeapTopicSelector* topic_selector = DmaBufHeapTopicSelector::GetInstance();
    if (topic_selector->IsDbhTopic(f_topic->get_name())) {
        DalDataReaderImpl* reader_handle_ = new DalDataReaderImpl(nullptr, nullptr);
        DalSubscriberImpl* sub_handle_ = reinterpret_cast<DalSubscriberImpl*>(sub->handle_);

        if (f_qos.reliability().kind == BEST_EFFORT_RELIABILITY_QOS) {
            reader_handle_->dbh_reader_ = new DalDbhBestEffortReader();
        } else {
            reader_handle_->dbh_reader_ = new DalDbhReliableReader();
        }

        reader_handle_->dbh_reader_->SetFastddsDomainParticipant(
            sub_handle_->FastddsDomainParticipant());
        reader_handle_->dbh_reader_->SetFastddsSubscriber(f_sub);
        reader_handle_->dbh_reader_->SetDbhSendNotifyReaderListener(f_listener);
        reader_handle_->dbh_reader_->SetDbhSendNotifyReaderQos(f_qos);
        reader_handle_->dbh_reader_->SetDbhSendNotifyReaderStatusMask(f_mask);
        reader_handle_->dbh_reader_->SetTypeSupport(d_reader->type_support_impl_);
        reader_handle_->dbh_reader_->SetOriginTopicName(f_topic->get_name());
        if (!reader_handle_->dbh_reader_->CreateDbhBuiltinEntities()) {
            LOG_ERROR_WITH_LOCATION() << "create dbh builtin entities failed." << LOG_ENDL;
            delete reader_handle_;
            dal_datareader_free(d_reader);
            return nullptr;
        }

        // d_reader could be created in on_subscription_matched, check it first.
        // EntityMappingAddDataReader(f_reader, d_reader);
        dal_datareader_t* d_reader_tmp = EntityMappingGetOrAddDataReader(
            reader_handle_->dbh_reader_->GetDbhSendNotifyReader(), d_reader);
        if (d_reader_tmp != d_reader) {
            dal_datareader_free(d_reader);
            d_reader_tmp->type_support_impl_ = topic_desc->type_support_impl_;
            d_reader = d_reader_tmp;
        }

        reader_handle_->SetFastddsDomainParticipant(sub_handle_->FastddsDomainParticipant());
        reader_handle_->SetFastddsSubscriber(f_sub);
        reader_handle_->type_ = DalDataReaderImpl::ReaderType::DBH_READER;
        d_reader->handle_ = reader_handle_;
        return d_reader;
    } else if (topic_selector->IsMixedTopic(f_topic->get_name())) {
    } else {
        auto f_reader = f_sub->create_datareader(f_topic, f_qos, f_listener, f_mask);
        if (!f_reader) {
            LOG_ERROR_WITH_LOCATION() << "create datareader failed." << LOG_ENDL;
            dal_datareader_free(d_reader);
            return nullptr;
        }

        // d_reader could be created in on_subscription_matched, check it first.
        // EntityMappingAddDataReader(f_reader, d_reader);
        dal_datareader_t* d_reader_tmp = EntityMappingGetOrAddDataReader(f_reader, d_reader);
        if (d_reader_tmp != d_reader) {
            dal_datareader_free(d_reader);
            d_reader_tmp->type_support_impl_ = topic_desc->type_support_impl_;
            d_reader = d_reader_tmp;
        }

        DalDataReaderImpl* reader_handle_ = new DalDataReaderImpl(f_reader, f_listener);
        DalSubscriberImpl* sub_handle_ = reinterpret_cast<DalSubscriberImpl*>(sub->handle_);
        reader_handle_->SetFastddsDomainParticipant(sub_handle_->FastddsDomainParticipant());
        reader_handle_->SetFastddsSubscriber(f_sub);
        reader_handle_->type_ = DalDataReaderImpl::ReaderType::DDS_READER;
        d_reader->handle_ = reader_handle_;
        return d_reader;
    }

    return nullptr;
}

dal_datareader_t* dal_subscriber_create_datareader_with_profile(dal_subscriber_t* sub,
                                                                dal_topic_description_t* topic_desc,
                                                                dal_datareader_qos_t* qos,
                                                                const char* profile_name,
                                                                dal_datareader_listener_t* listener,
                                                                dal_status_mask_t mask)
{
    if (!profile_name || strlen(profile_name) == 0) {
        return dal_subscriber_create_datareader(sub, topic_desc, qos, listener, mask);
    }

    dal_ret_t d_ret = DAL_RETCODE_OK;

    Subscriber* f_sub = get_fastdds_subscriber(sub);
    if (!f_sub) {
        LOG_ERROR_WITH_LOCATION() << "get fastdds subscriber failed." << LOG_ENDL;
        return nullptr;
    }

    auto f_topic = get_fastdds_topic_desc(topic_desc);
    if (!f_topic) {
        LOG_ERROR_WITH_LOCATION() << "get fastdds topic description failed." << LOG_ENDL;
        return nullptr;
    }

    dal_datareader_t* d_reader = dal_datareader_allocate();
    if (!d_reader) {
        LOG_ERROR_WITH_LOCATION() << "dal datareader allocate failed." << LOG_ENDL;
        return nullptr;
    }

    if (!topic_desc->type_support_impl_) {
        LOG_ERROR_WITH_LOCATION() << "topic description type support is nullptr." << LOG_ENDL;
        dal_datareader_free(d_reader);
        return nullptr;
    }
    d_reader->type_support_impl_ = topic_desc->type_support_impl_;

    DataReaderQos f_qos;
    if (!ConfigManager::GetInstance()->getFastddsProfilePath().empty()) {
        try {
            f_sub->get_datareader_qos_from_profile(profile_name, f_qos);
        }
        catch (...) {
            LOG_ERROR_WITH_LOCATION()
                << "datareader qos profile[" << profile_name << "] in xml are not effective.";
            dal_datareader_free(d_reader);
            return nullptr;
        }
    } else {
        d_ret = QosConverter::GetInstance()->ConvertDataReaderQosFromDalToFastdds(qos, &f_qos);
        if (DAL_RETCODE_OK != d_ret) {
            LOG_ERROR_WITH_LOCATION() << "convert datareader qos failed." << LOG_ENDL;
            dal_datareader_free(d_reader);
            return nullptr;
        }
    }
    f_qos.endpoint().history_memory_policy =
        eprosima::fastrtps::rtps::MemoryManagementPolicy::PREALLOCATED_WITH_REALLOC_MEMORY_MODE;

    StatusMask f_mask;
    d_ret = StatusMaskConverter::GetInstance()->ConvertStatusMaskFromDalToFastdds(mask, &f_mask);
    if (DAL_RETCODE_OK != d_ret) {
        LOG_ERROR_WITH_LOCATION() << "convert datareader statusmask failed." << LOG_ENDL;
        dal_datareader_free(d_reader);
        return nullptr;
    }

    DataReaderListenerImpl* f_listener =
        listener ? reinterpret_cast<DataReaderListenerImpl*>(listener->handle_) : nullptr;

    using namespace dal_dmabufheap;

    DmaBufHeapTopicSelector* topic_selector = DmaBufHeapTopicSelector::GetInstance();
    if (topic_selector->IsDbhTopic(f_topic->get_name())) {
        DalDataReaderImpl* reader_handle_ = new DalDataReaderImpl(nullptr, nullptr);
        DalSubscriberImpl* sub_handle_ = reinterpret_cast<DalSubscriberImpl*>(sub->handle_);

        if (f_qos.reliability().kind == BEST_EFFORT_RELIABILITY_QOS) {
            reader_handle_->dbh_reader_ = new DalDbhBestEffortReader();
        } else {
            reader_handle_->dbh_reader_ = new DalDbhReliableReader();
        }

        reader_handle_->dbh_reader_->SetFastddsDomainParticipant(
            sub_handle_->FastddsDomainParticipant());
        reader_handle_->dbh_reader_->SetFastddsSubscriber(f_sub);
        reader_handle_->dbh_reader_->SetDbhSendNotifyReaderListener(f_listener);
        reader_handle_->dbh_reader_->SetDbhSendNotifyReaderQos(f_qos);
        reader_handle_->dbh_reader_->SetDbhSendNotifyReaderStatusMask(f_mask);
        reader_handle_->dbh_reader_->SetTypeSupport(d_reader->type_support_impl_);
        reader_handle_->dbh_reader_->SetOriginTopicName(f_topic->get_name());
        if (!reader_handle_->dbh_reader_->CreateDbhBuiltinEntities()) {
            LOG_ERROR_WITH_LOCATION() << "create dbh builtin entities failed." << LOG_ENDL;
            delete reader_handle_;
            dal_datareader_free(d_reader);
            return nullptr;
        }

        // d_reader could be created in on_subscription_matched, check it first.
        // EntityMappingAddDataReader(f_reader, d_reader);
        dal_datareader_t* d_reader_tmp = EntityMappingGetOrAddDataReader(
            reader_handle_->dbh_reader_->GetDbhSendNotifyReader(), d_reader);
        if (d_reader_tmp != d_reader) {
            dal_datareader_free(d_reader);
            d_reader_tmp->type_support_impl_ = topic_desc->type_support_impl_;
            d_reader = d_reader_tmp;
        }

        reader_handle_->SetFastddsDomainParticipant(sub_handle_->FastddsDomainParticipant());
        reader_handle_->SetFastddsSubscriber(f_sub);
        reader_handle_->type_ = DalDataReaderImpl::ReaderType::DBH_READER;
        d_reader->handle_ = reader_handle_;
        return d_reader;
    } else if (topic_selector->IsMixedTopic(f_topic->get_name())) {
        std::cout << "mixed topic" << std::endl;
        return nullptr;
    } else {
        auto f_reader = f_sub->create_datareader(f_topic, f_qos, f_listener, f_mask);
        if (!f_reader) {
            LOG_ERROR_WITH_LOCATION() << "create datareader failed." << LOG_ENDL;
            dal_datareader_free(d_reader);
            return nullptr;
        }

        // d_reader could be created in on_subscription_matched, check it first.
        // EntityMappingAddDataReader(f_reader, d_reader);
        dal_datareader_t* d_reader_tmp = EntityMappingGetOrAddDataReader(f_reader, d_reader);
        if (d_reader_tmp != d_reader) {
            dal_datareader_free(d_reader);
            d_reader_tmp->type_support_impl_ = topic_desc->type_support_impl_;
            d_reader = d_reader_tmp;
        }

        DalDataReaderImpl* reader_handle_ = new DalDataReaderImpl(f_reader, f_listener);
        DalSubscriberImpl* sub_handle_ = reinterpret_cast<DalSubscriberImpl*>(sub->handle_);
        reader_handle_->SetFastddsDomainParticipant(sub_handle_->FastddsDomainParticipant());
        reader_handle_->SetFastddsSubscriber(f_sub);
        reader_handle_->type_ = DalDataReaderImpl::ReaderType::DDS_READER;
        d_reader->handle_ = reader_handle_;
        return d_reader;
    }
}

dal_ret_t dal_subscriber_delete_datareader(dal_subscriber_t* sub, dal_datareader_t* reader)
{
    DalDataReaderImpl* reader_impl = reinterpret_cast<DalDataReaderImpl*>(reader->handle_);

    if (reader_impl->type_ == DalDataReaderImpl::ReaderType::DDS_READER) {
        Subscriber* f_sub = get_fastdds_subscriber(sub);
        if (!f_sub) {
            LOG_ERROR_WITH_LOCATION() << "get fastdds subscriber failed." << LOG_ENDL;
            return DAL_RETCODE_BAD_PARAMETER;
        }

        DataReader* f_reader = get_fastdds_datareader(reader);
        if (!f_reader) {
            LOG_ERROR_WITH_LOCATION() << "get fastdds datareader failed." << LOG_ENDL;
            return DAL_RETCODE_BAD_PARAMETER;
        }

        ReturnCode_t f_ret = f_sub->delete_datareader(f_reader);
        dal_ret_t d_ret = RetTypeConverter::GetInstance()->ConvertRetFromFastddsToDal(f_ret);
        if (DAL_RETCODE_OK != d_ret) {
            LOG_ERROR_WITH_LOCATION() << "delete datareader failed." << LOG_ENDL;
            return d_ret;
        }

        EntityMappingRemoveDataReader(f_reader);

        DalDataReaderImpl* reader_impl = reinterpret_cast<DalDataReaderImpl*>(reader->handle_);
        delete reader_impl;
        dal_datareader_free(reader);
        reinterpret_cast<dal_datareader_t*>(reader)->handle_ = nullptr;

        return DAL_RETCODE_OK;

    } else if (reader_impl->type_ == DalDataReaderImpl::ReaderType::DBH_READER) {
        DataReader* f_reader = get_fastdds_datareader(reader);
        EntityMappingRemoveDataReader(f_reader);
    
        delete reader_impl;
        dal_datareader_free(reader);
        reinterpret_cast<dal_datareader_t*>(reader)->handle_ = nullptr;

    } else {
        LOG_ERROR_WITH_LOCATION() << "reader type is invalid." << LOG_ENDL;
        return DAL_RETCODE_BAD_PARAMETER;
    }

    return DAL_RETCODE_ERROR;
}

dal_ret_t dal_datareader_read_next_sample(dal_datareader_t* reader,
                                          dal_data data,
                                          dal_sample_info_t* d_sample_info)
{
    DataReader* f_reader = get_fastdds_datareader(reader);
    if (!f_reader) {
        LOG_ERROR_WITH_LOCATION() << "get fastdds datareader failed." << LOG_ENDL;
        return DAL_RETCODE_BAD_PARAMETER;
    }

    dal_fastrtps_shared_cpp::SerializedData sdata;
    sdata.is_cdr_buffer = false;
    sdata.data = data;
    sdata.impl = reader->type_support_impl_;

    StackAllocatedSequence<void*, 1> data_values;
    const_cast<void**>(data_values.buffer())[0] = &sdata;
    SampleInfoSeq info_seq{1};
    ReturnCode_t f_ret = f_reader->read(data_values, info_seq, 1);
    if (ReturnCode_t::RETCODE_OK == f_ret) {
        return SampleInfoConverter::GetInstance()->ConvertSampleInfoFromFastddsToDal(
            d_sample_info, &(info_seq[0]));
    }
    return RetTypeConverter::GetInstance()->ConvertRetFromFastddsToDal(f_ret);
}

dal_ret_t dal_datareader_take_next_sample(dal_datareader_t* reader,
                                          dal_data data,
                                          dal_sample_info_t* d_sample_info)
{
    DalDataReaderImpl* reader_impl = reinterpret_cast<DalDataReaderImpl*>(reader->handle_);
    if (reader_impl->type_ == DalDataReaderImpl::ReaderType::DDS_READER) {
        DataReader* f_reader = get_fastdds_datareader(reader);
        if (!f_reader) {
            LOG_ERROR_WITH_LOCATION() << "get fastdds datareader failed." << LOG_ENDL;
            return DAL_RETCODE_BAD_PARAMETER;
        }

        dal_fastrtps_shared_cpp::SerializedData sdata;
        sdata.is_cdr_buffer = false;
        sdata.data = data;
        sdata.impl = reader->type_support_impl_;

        StackAllocatedSequence<void*, 1> data_values;
        const_cast<void**>(data_values.buffer())[0] = &sdata;
        SampleInfoSeq info_seq{1};
        ReturnCode_t f_ret = f_reader->take(data_values, info_seq, 1);
        if (ReturnCode_t::RETCODE_OK == f_ret) {
            return SampleInfoConverter::GetInstance()->ConvertSampleInfoFromFastddsToDal(
                d_sample_info, &(info_seq[0]));
        }
        return RetTypeConverter::GetInstance()->ConvertRetFromFastddsToDal(f_ret);

    } else if (reader_impl->type_ == DalDataReaderImpl::ReaderType::DBH_READER) {
        SampleInfoSeq info_seq{1};
        DalDataReaderImpl* reader_impl = reinterpret_cast<DalDataReaderImpl*>(reader->handle_);
        if (!reader_impl->dbh_reader_->RecvDbhSendNotifyMsg(info_seq)) {
            if (d_sample_info) {
                d_sample_info->valid_data = false;
            }
            return DAL_RETCODE_ERROR;
        }
        SampleInfoConverter::GetInstance()->ConvertSampleInfoFromFastddsToDal(d_sample_info,
                                                                            &(info_seq[0]));

        reader_impl->dbh_reader_->ParseDbhSendNotifyMsg();
        reader_impl->dbh_reader_->SetDbhRecvNotifyMsg();
        // if (!reader_impl->dbh_reader_->GetMsgFromDbhBlock(data)) {
        //     return DAL_RETCODE_ERROR;
        // }

        if (!reader_impl->dbh_reader_->SendDbhRecvNotifyMsg()) {
            return DAL_RETCODE_ERROR;
        }

        // std::cout << "dal_datareader_take_next_sample_dmabufheap succeed" << std::endl;
        return DAL_RETCODE_OK;
    } else {
        std::cout << "reader type is invalid." << std::endl;
    }

    return DAL_RETCODE_ERROR;
}

dal_guid_t dal_datareader_get_guid(dal_datareader_t* reader)
{
    dal_guid_t d_guid = {0};
    DataReader* f_reader = get_fastdds_datareader(reader);
    if (!f_reader) {
        LOG_ERROR_WITH_LOCATION() << "get fastdds datareader failed." << LOG_ENDL;
        return d_guid;
    }

    auto f_guid = f_reader->guid();
    GuidConverter::GetInstance()->ConvertGuidFromFastddsToDal(&f_guid, &d_guid);
    return d_guid;
}
