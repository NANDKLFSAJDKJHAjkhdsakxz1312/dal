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

#ifndef _DAL_FASTDDS_CLIENT_LISTENER_IMPL_HPP_
#define _DAL_FASTDDS_CLIENT_LISTENER_IMPL_HPP_

#include <set>
#include "dal_fastdds/entity_impl/DalClientImpl.hpp"
#include <fastdds/dds/subscriber/DataReaderListener.hpp>

using namespace eprosima::fastdds::dds;

class ClientRespReaderListenerImpl : public DataReaderListener
{
public:
    explicit ClientRespReaderListenerImpl(DalClientImpl* dal_client_impl)
        : dal_client_impl_(dal_client_impl){};

    void on_data_available(DataReader* reader);
    void on_subscription_matched(DataReader* reader, const SubscriptionMatchedStatus& info) final;

    size_t get_unread_responses();
    void set_on_new_response_callback(void* user_data, dal_client_on_response_t callback);

private:
    DalClientImpl* dal_client_impl_;
    std::set<eprosima::fastrtps::rtps::GUID_t> matched_writers_;
    dal_client_on_response_t on_resp_cb_{nullptr};
    const void* user_data_{nullptr};
    std::mutex on_new_resp_mutex_;
};

#endif  // _DAL_FASTDDS_CLIENT_LISTENER_IMPL_HPP_