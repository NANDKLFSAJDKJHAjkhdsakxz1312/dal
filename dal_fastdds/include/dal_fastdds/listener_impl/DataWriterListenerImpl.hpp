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

#ifndef _DAL_FASTDDS_DATAWRITER_LISTENER_IMPL_HPP_
#define _DAL_FASTDDS_DATAWRITER_LISTENER_IMPL_HPP_

#include "dal/topic.h"
#include "dal/publisher.h"
#include "dal_fastdds/utils/ReferenceCount.hpp"
#include "dal_fastdds/converter/StatusConverter.hpp"
#include <fastdds/dds/publisher/DataWriterListener.hpp>

using namespace eprosima::fastdds::dds;

class DataWriterListenerImpl : public DataWriterListener
{
public:
    explicit DataWriterListenerImpl(dal_datawriter_listener_callbacks_t callbacks);
    virtual ~DataWriterListenerImpl() override;

    void on_liveliness_lost(DataWriter* writer, const LivelinessLostStatus& status) override;

    void on_offered_deadline_missed(DataWriter* writer,
                                    const OfferedDeadlineMissedStatus& status) override;

    void on_offered_incompatible_qos(DataWriter* writer,
                                     const OfferedIncompatibleQosStatus& status) override;

    void on_publication_matched(DataWriter* writer, const PublicationMatchedStatus& info) override;

    dal_datawriter_listener_callbacks_t GetCallbacks();

protected:
    dal_datawriter_listener_callbacks_t callbacks_;
};

#endif  // _DAL_FASTDDS_DATAWRITER_LISTENER_IMPL_HPP_