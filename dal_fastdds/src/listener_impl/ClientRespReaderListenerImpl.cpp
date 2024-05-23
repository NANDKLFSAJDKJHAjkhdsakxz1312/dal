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

#include "dal_fastdds/listener_impl/ClientRespReaderListenerImpl.hpp"
#include "dal_fastdds/utils/log.hpp"

using namespace eprosima::fastdds::dds;

void ClientRespReaderListenerImpl::on_data_available(DataReader* reader) {}

void ClientRespReaderListenerImpl::on_subscription_matched(DataReader* reader,
                                                           const SubscriptionMatchedStatus& info)
{
    if (!dal_client_impl_)
        return;

    auto guid = eprosima::fastrtps::rtps::iHandle2GUID(info.last_publication_handle);
    if (info.current_count_change == 1) {
        matched_writers_.insert(guid);
    } else if (info.current_count_change == -1) {
        matched_writers_.erase(guid);
    } else {
        return;
    }

    dal_client_impl_->resp_reader_matched_count_.store(matched_writers_.size());
}