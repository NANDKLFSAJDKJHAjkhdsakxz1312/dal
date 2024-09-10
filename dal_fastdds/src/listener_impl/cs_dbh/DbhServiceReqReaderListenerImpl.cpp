/*
 * Copyright (c) 2024 Black Sesame Technologies
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "dal_fastdds/entity_impl/DalServiceImpl.hpp"
#include "dal_fastdds/listener_impl/cs_dbh/DbhServiceReqReaderListenerImpl.hpp"
#include "dal_fastdds/listener_impl/cs_dbh/DbhServiceRespWriterListenerImpl.hpp"
#include "dal_fastdds/utils/log.hpp"

using namespace eprosima::fastdds::dds;

DbhServiceReqReaderListenerImpl::DbhServiceReqReaderListenerImpl(DalServiceImpl* dal_service_impl)
    : dal_service_impl_(dal_service_impl)
{
}

void DbhServiceReqReaderListenerImpl::on_data_available(DataReader* reader)
{
    std::unique_lock<std::mutex> lock_mutex(on_new_req_mutex_);
    if (on_req_cb_) {
        uint64_t unread_req_cnt = get_unread_requests();

        if (unread_req_cnt > 0) {
            on_req_cb_(user_data_);
        }
    }
}

void DbhServiceReqReaderListenerImpl::on_subscription_matched(DataReader* reader,
                                                              const SubscriptionMatchedStatus& info)
{
    if (dal_service_impl_ == nullptr)
        return;

    auto guid = eprosima::fastrtps::rtps::iHandle2GUID(info.last_publication_handle);
    if (info.current_count_change == -1) {
        auto listener = reinterpret_cast<DbhServiceRespWriterListenerImpl*>(
            dal_service_impl_->dbh_service->dbh_resp_writer_->dds_dbh_send_notify_writer_listener_);
        listener->endpoint_erase_if_exists(iHandle2GUID(info.last_publication_handle));
    }
}

size_t DbhServiceReqReaderListenerImpl::get_unread_requests()
{
    auto reader_ = reinterpret_cast<DataReader*>(
        dal_service_impl_->dbh_service->dbh_req_reader_->dds_dbh_send_notify_reader_);
    return reader_->get_unread_count();
}

void DbhServiceReqReaderListenerImpl::set_on_new_request_callback(dal_service_on_request_t callback,
                                                                  const void* user_data)
{
    auto reader_ = reinterpret_cast<DataReader*>(
        dal_service_impl_->dbh_service->dbh_req_reader_->dds_dbh_send_notify_reader_);

    // handle reqonses before service is created.
    if (callback) {
        auto unread_req_cnt = get_unread_requests();

        std::lock_guard<std::mutex> lock_mutex(on_new_req_mutex_);
        if (unread_req_cnt > 0) {
            callback(user_data);
        }

        user_data_ = user_data;
        on_req_cb_ = callback;

        StatusMask mask = reader_->get_status_mask();
        mask |= StatusMask::data_available();
        reader_->set_listener(this, mask);
    } else {
        std::lock_guard<std::mutex> lock_mutex(on_new_req_mutex_);

        StatusMask mask = reader_->get_status_mask();
        mask &= ~StatusMask::data_available();
        reader_->set_listener(this, mask);

        user_data_ = nullptr;
        on_req_cb_ = nullptr;
    }
}