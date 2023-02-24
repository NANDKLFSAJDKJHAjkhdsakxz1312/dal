/*
  © 2022 BLACK SESAME TECHNOLOGIES
 All rights reserved.
 (This product is licensed to: [Hanhai-ADSP Autonomous Driving Solution Platform]
 This computer software is protected by copyright law and international treaties.
 Use, reproduction, or distribution of this software is subject to the license agreement between you and Black Sesame Technologies.  
 Unauthorized reproduction or distribution of this program, or any portion of it, may result in severe civil and criminal penalties and will be prosecuted to the maximum extent possible under the law.
*/

#include <iostream>
#include <atomic>

#include "hmw/allocator.h"
#include "hmw/error_handling.h"
#include "hmw/domain_participant.h"
#include "hmw/publisher.h"
#include "hmw/subscriber.h"
#include "hmw_fastdds/status_convert.h"
#include "hmw_fastdds/statusmask_convert.h"
#include "hmw_fastdds/qos_convert.h"
#include "hmw_fastdds/ret_type_convert.h"
#include "hmw_fastdds/ref_count.h"
#include "hmw_fastdds/entity_impl.h"
#include <fastdds/dds/domain/DomainParticipant.hpp>
#include <fastdds/dds/domain/DomainParticipantFactory.hpp>
#include <fastdds/dds/domain/DomainParticipantListener.hpp>
#include <fastdds/dds/topic/TypeSupport.hpp>
#include <fastdds/dds/subscriber/Subscriber.hpp>
#include <fastdds/dds/publisher/Publisher.hpp>
#include <fastdds/dds/subscriber/SampleInfo.hpp>

using namespace eprosima::fastdds::dds;
using namespace eprosima::fastrtps::types;

// PARTICIPANT
class DomainParticipantListenerImpl : public DomainParticipantListener
{
public:
    DomainParticipantListenerImpl() {}

    DomainParticipantListenerImpl(hmw_domain_participant_listener_callbacks_t callbacks):
        callbacks_(callbacks) {}

    ~DomainParticipantListenerImpl() override {}

    void on_inconsistent_topic(
        Topic* topic,
        InconsistentTopicStatus status) override {
            if (callbacks_.on_inconsistent_topic == nullptr) 
                return;
            hmw_topic_t  hmw_topic;
            hmw_inconsistent_topic_status_t hmw_status;
            hmw_topic.handle_ = static_cast<void *>(topic);
            if (!hmw_convert_inconsistent_topic_status_from_fastdds_to_hmw(
                &status, &hmw_status))
                return;
            (callbacks_.on_inconsistent_topic)(&hmw_topic, &hmw_status);
        }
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
    void on_data_on_readers(
        Subscriber* sub) override {
            if (callbacks_.on_data_on_readers == nullptr) 
                return;
            hmw_subscriber_t hmw_sub;
            hmw_sub.handle_ = static_cast<void *>(sub);
            (callbacks_.on_data_on_readers)(&hmw_sub); 
        }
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
        DataReader* reader) override {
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
    hmw_domain_participant_listener_callbacks_t callbacks_;

public:
    HmwRefCount ref_count;
};

class HmwDomainParticipantImpl : public EntityImpl
{
public:
    HmwDomainParticipantImpl(
        DomainParticipant * fastdds_participant,
        DomainParticipantListenerImpl * listener) {
            fastdds_participant_ = fastdds_participant;
            listener_ = listener;
            if (listener_)
                listener_->ref_count.Increase();
    }

    ~HmwDomainParticipantImpl(){
        if (listener_)
            listener_->ref_count.Decrease();
    }

    DomainParticipant *& fastddsDomainParticipant() { return fastdds_participant_; }

private:
    DomainParticipantListenerImpl * listener_ = nullptr;
    DomainParticipant * fastdds_participant_ = nullptr;
};

hmw_domain_participant_listener_t * 
hmw_create_domain_participant_listener(hmw_domain_participant_listener_callbacks_t * callbacks)
{
    hmw_domain_participant_listener_t * listener = hmw_domain_participant_listener_allocate();
    listener->handle_ = (void *)(new DomainParticipantListenerImpl(*callbacks));
    return listener;
}

hmw_ret_t hmw_delete_domain_participant_listener(hmw_domain_participant_listener_t * listener)
{
    DomainParticipantListenerImpl* f_listener_impl =
        (DomainParticipantListenerImpl *)((hmw_domain_participant_listener_t *)listener->handle_);
    if (f_listener_impl->ref_count.Get() > 0){
        std::cerr <<
            "[hmw][ERROR]: can't delete domain participant listener because it's entity still exist."
            << std::endl;
        return HMW_RETCODE_PRECONDITION_NOT_MET;
    }

    delete((hmw_domain_participant_listener_t *)listener->handle_);
    hmw_domain_participant_listener_free(listener);
    return HMW_RETCODE_OK;
}

hmw_domain_participant_t * hmw_create_domain_participant(
    hmw_domain_id domain_id,
    hmw_domain_participant_qos_t * qos,
    hmw_domain_participant_listener_t * listener,
    hmw_status_mask_t mask)
{
    hmw_ret_t ret = HMW_RETCODE_OK;
    hmw_domain_participant_t * participant = hmw_domain_participant_allocate();

    DomainParticipantQos f_qos;
    ret = hmw_convert_participant_qos_from_hmw_to_fastdds(qos, &f_qos);
    if (HMW_RETCODE_OK != ret) {
        return nullptr;
    }

    StatusMask f_mask;
    ret = hmw_convert_statusmask_from_hmw_to_fastdds(mask, &f_mask);
    if (HMW_RETCODE_OK != ret) {
        return nullptr;
    }

    DomainParticipantListenerImpl * f_listener =
        listener ? (DomainParticipantListenerImpl *)listener->handle_ : nullptr;

    DomainParticipant * f_dp = DomainParticipantFactory::get_instance()->create_participant(
        domain_id, f_qos, f_listener, f_mask);
    if (f_dp) {
        participant->handle_ = new HmwDomainParticipantImpl(f_dp, f_listener);
    }

    return participant;
}

hmw_ret_t hmw_delete_domain_participant(hmw_domain_participant_t * participant)
{
    DomainParticipant * f_dp =
        ((HmwDomainParticipantImpl *)participant->handle_)->fastddsDomainParticipant();
    ReturnCode_t fret = DomainParticipantFactory::get_instance()->delete_participant(f_dp);

    hmw_ret_t hret = hmw_convert_ret_from_fastdds_to_hmw(fret);
    if (HMW_RETCODE_OK != hret)
        return hret;

    delete ((HmwDomainParticipantImpl *)participant->handle_);
    hmw_domain_participant_free(participant);
    return HMW_RETCODE_OK;
}

// PUBLISHER
class PublisherListenerImpl : public PublisherListener
{
public:
    PublisherListenerImpl() {}

    PublisherListenerImpl(hmw_publisher_listener_callbacks_t callbacks):
        callbacks_(callbacks) {}

    ~PublisherListenerImpl() override {}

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

    HmwRefCount ref_count;

private:
    hmw_publisher_listener_callbacks_t callbacks_;  
};

class HmwPublisherImpl : public EntityImpl
{
public:
    HmwPublisherImpl(Publisher * fastdds_pub, PublisherListenerImpl * listener) {
        fastdds_pub_ = fastdds_pub;
        listener_ = listener;
        if (listener_)
            listener_->ref_count.Increase();
    }

    ~HmwPublisherImpl(){
        if (listener_)
            listener_->ref_count.Decrease();
    }

    Publisher *& fastddsPublisher() { return fastdds_pub_; }

private:
    PublisherListenerImpl * listener_ = nullptr;
    Publisher * fastdds_pub_ = nullptr;
};

hmw_publisher_listener_t *
hmw_create_publisher_listener(hmw_publisher_listener_callbacks_t * callbacks)
{
    hmw_publisher_listener_t * listener = hmw_publisher_listener_allocate();
    listener->handle_ = (void *)(new PublisherListenerImpl(*callbacks));
    return listener;
}

hmw_ret_t hmw_delete_publisher_listener(hmw_publisher_listener_t * listener)
{   
    PublisherListenerImpl* f_listener_impl =
        (PublisherListenerImpl *)((hmw_publisher_listener_t *)listener->handle_);
    if (f_listener_impl->ref_count.Get() > 0){
        std::cerr <<
            "[hmw][ERROR]: can't delete publisher listener because it's publisher still exist."
            << std::endl;
        return HMW_RETCODE_PRECONDITION_NOT_MET;
    }

    delete((hmw_publisher_listener_t *)listener->handle_);
    hmw_publisher_listener_free(listener);
    return HMW_RETCODE_OK;
}

hmw_publisher_t * hmw_domain_participant_create_publisher(
    hmw_domain_participant_t * participant,
    hmw_publisher_qos_t * qos,
    hmw_publisher_listener_t * listener,
    hmw_status_mask_t mask)
{
    hmw_ret_t ret = HMW_RETCODE_OK;
    hmw_publisher_t * publisher = hmw_publisher_allocate();

    PublisherQos f_qos;
    ret = hmw_convert_publisher_qos_from_hmw_to_fastdds(qos, &f_qos);
    if (HMW_RETCODE_OK != ret) {
        return nullptr;
    }

    StatusMask f_mask;
    ret = hmw_convert_statusmask_from_hmw_to_fastdds(mask, &f_mask);
    if (HMW_RETCODE_OK != ret) {
        return nullptr;
    }

    PublisherListenerImpl * f_listener =
        listener ? (PublisherListenerImpl *)listener->handle_ : nullptr;

    Publisher * f_pub = ((HmwDomainParticipantImpl *)participant->handle_)->
        fastddsDomainParticipant()->create_publisher(f_qos, f_listener, f_mask);
    if (f_pub) {
        publisher->handle_ = new HmwPublisherImpl(f_pub, f_listener);
    }

    return publisher;
}

hmw_ret_t hmw_domain_participant_delete_publisher(
    hmw_domain_participant_t * participant,
    hmw_publisher_t * pub)
{
    Publisher * f_pub = ((HmwPublisherImpl *)pub->handle_)->fastddsPublisher();
    ReturnCode_t fret = ((HmwDomainParticipantImpl *)participant->handle_)->
        fastddsDomainParticipant()->delete_publisher(f_pub);

    hmw_ret_t hret = hmw_convert_ret_from_fastdds_to_hmw(fret);
    if (HMW_RETCODE_OK != hret)
        return hret;

    delete ((HmwPublisherImpl *)pub->handle_);
    hmw_publisher_free(pub);
    return HMW_RETCODE_OK;  
}

// SUBSCRIBER
class SubscriberListenerImpl : public SubscriberListener
{
public:
    SubscriberListenerImpl() {}

    SubscriberListenerImpl(hmw_subscriber_listener_callbacks_t callbacks):
        callbacks_(callbacks) {}

    ~SubscriberListenerImpl() override {}

    void on_data_on_readers(
        Subscriber* sub) {
            if (callbacks_.on_data_on_readers == nullptr) 
                return;
            hmw_subscriber_t hmw_sub;
            hmw_sub.handle_ = static_cast<void *>(sub);
            (callbacks_.on_data_on_readers)(&hmw_sub); 
        }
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
    HmwRefCount ref_count;

private:
    hmw_subscriber_listener_callbacks_t callbacks_;
};

class HmwSubscriberImpl : public EntityImpl
{
public:
    HmwSubscriberImpl(Subscriber * fastdds_sub, SubscriberListenerImpl * listener) {
        fastdds_sub_ = fastdds_sub;
        listener_ = listener;
        if (listener_)
            listener_->ref_count.Increase();
    }

    ~HmwSubscriberImpl() {
        if (listener_)
            listener_->ref_count.Decrease();
    }

    Subscriber *& fastddsSubscriber() { return fastdds_sub_; }

private:
    SubscriberListenerImpl * listener_ = nullptr;
    Subscriber * fastdds_sub_ = nullptr;
};

hmw_subscriber_listener_t *
hmw_create_subscriber_listener(hmw_subscriber_listener_callbacks_t * callbacks)
{
    hmw_subscriber_listener_t * listener = hmw_subscriber_listener_allocate();
    listener->handle_ = (void *)(new SubscriberListenerImpl(*callbacks));
    return listener;
}

hmw_ret_t hmw_delete_subscriber_listener(hmw_subscriber_listener_t * listener)
{
    SubscriberListenerImpl* f_listener_impl =
        (SubscriberListenerImpl *)((hmw_subscriber_listener_t *)listener->handle_);
    if (f_listener_impl->ref_count.Get() > 0){
        std::cerr <<
            "[hmw][ERROR]: can't delete subscriber listener because it's subscriber still exist."
            << std::endl;
        return HMW_RETCODE_PRECONDITION_NOT_MET;
    }

    delete((hmw_subscriber_listener_t *)listener->handle_);
    hmw_subscriber_listener_free(listener);
    return HMW_RETCODE_OK;
}

hmw_subscriber_t * hmw_domain_participant_create_subscriber(
    hmw_domain_participant_t * participant,
    hmw_subscriber_qos_t * qos,
    hmw_subscriber_listener_t * listener,
    hmw_status_mask_t mask)
{
    hmw_ret_t ret = HMW_RETCODE_OK;
    hmw_subscriber_t * subscriber = hmw_subscriber_allocate();

    SubscriberQos f_qos;
    ret = hmw_convert_subscriber_qos_from_hmw_to_fastdds(qos, &f_qos);
    if (HMW_RETCODE_OK != ret) {
        return nullptr;
    }

    StatusMask f_mask;
    ret = hmw_convert_statusmask_from_hmw_to_fastdds(mask, &f_mask);
    if (HMW_RETCODE_OK != ret) {
        return nullptr;
    }

    SubscriberListenerImpl * f_listener =
        listener ? (SubscriberListenerImpl *)listener->handle_ : nullptr;
    
    Subscriber * f_sub = ((HmwDomainParticipantImpl *)(participant->handle_))->
        fastddsDomainParticipant()->create_subscriber(f_qos, f_listener, f_mask);
    if (f_sub) {
        subscriber->handle_ = new HmwSubscriberImpl(f_sub, f_listener);
    }

    return subscriber;
}

hmw_ret_t hmw_domain_participant_delete_subscriber(
    hmw_domain_participant_t * participant,
    hmw_subscriber_t * sub)
{
    Subscriber * f_sub = ((HmwSubscriberImpl *)sub->handle_)->fastddsSubscriber();
    ReturnCode_t fret = ((HmwDomainParticipantImpl *)(participant->handle_))->
        fastddsDomainParticipant()->delete_subscriber(f_sub);
    
    hmw_ret_t hret = hmw_convert_ret_from_fastdds_to_hmw(fret);
    if (HMW_RETCODE_OK != hret)
        return hret;

    delete ((HmwSubscriberImpl *)sub->handle_);
    hmw_subscriber_free(sub);
    return HMW_RETCODE_OK;
}
