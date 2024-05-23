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

#include "dal/allocator.h"
#include "dal/client.h"
#include "dal_fastdds/utils/log.hpp"
#include "dal_fastdds/utils/EntityGetter.hpp"
#include "dal_fastdds/converter/QosConverter.hpp"
#include "dal_fastdds/entity_impl/DalServiceImpl.hpp"
#include "dal_fastdds/config_manager/ConfigManager.hpp"
#include "dal_utils/MsgLibLoader.hpp"

using namespace eprosima::fastdds::dds;

dal_client_t* dal_domain_participant_create_client(dal_domain_participant_t* participant,
                                                   const char* service_name,
                                                   const char* request_writer_type_name,
                                                   const char* response_reader_type_name,
                                                   dal_datawriter_qos_t* request_writer_qos,
                                                   dal_datareader_qos_t* response_reader_qos)
{
    DataWriterQos f_wqos;
    QosConverter::GetInstance()->ConvertDataWriterQosFromDalToFastdds(request_writer_qos, &f_wqos);
    f_wqos.endpoint().history_memory_policy =
        eprosima::fastrtps::rtps::MemoryManagementPolicy::PREALLOCATED_WITH_REALLOC_MEMORY_MODE;

#ifdef DAL_FASTDDS_DATA_SHARING_DISABLED
    f_wqos.data_sharing().off();
#endif

    DataReaderQos f_rqos;
    QosConverter::GetInstance()->ConvertDataReaderQosFromDalToFastdds(response_reader_qos, &f_rqos);
    f_rqos.endpoint().history_memory_policy =
        eprosima::fastrtps::rtps::MemoryManagementPolicy::PREALLOCATED_WITH_REALLOC_MEMORY_MODE;
#ifdef DAL_FASTDDS_DATA_SHARING_DISABLED
    f_rqos.data_sharing().off();
#endif

    return nullptr;
}

dal_client_t*
dal_domain_participant_create_client_with_profile(dal_domain_participant_t* participant,
                                                  const char* service_name,
                                                  const char* request_writer_type_name,
                                                  const char* response_reader_type_name,
                                                  dal_datawriter_qos_t* request_writer_qos,
                                                  dal_datareader_qos_t* response_reader_qos,
                                                  const char* request_writer_profile_name,
                                                  const char* response_reader_profile_name)
{
    DomainParticipant* f_participant = get_fastdds_domain_participant(participant);
    if (!f_participant) {
        LOG_ERROR_WITH_LOCATION() << "get fastdds domain participant failed." << LOG_ENDL;
        return nullptr;
    }

    const auto& dal_part_impl = reinterpret_cast<DalDomainParticipantImpl*>(participant->handle_);
    if (!dal_part_impl->CreateCSPubSub()) {
        LOG_ERROR_WITH_LOCATION() << "CreateCSPubSub failed." << LOG_ENDL;
        return nullptr;
    }

    DataWriterQos f_wqos;
    if (!request_writer_profile_name || strlen(request_writer_profile_name) == 0) {
        QosConverter::GetInstance()->ConvertDataWriterQosFromDalToFastdds(request_writer_qos,
                                                                          &f_wqos);
    } else {
        if (!ConfigManager::GetInstance()->getFastddsProfilePath().empty()) {
            try {
                dal_part_impl->CSPublisher()->get_datawriter_qos_from_profile(
                    request_writer_profile_name, f_wqos);
            }
            catch (...) {
                LOG_ERROR_WITH_LOCATION() << "get datawriter qos from profile failed." << LOG_ENDL;
                QosConverter::GetInstance()->ConvertDataWriterQosFromDalToFastdds(
                    request_writer_qos, &f_wqos);
            }
        }
    }
    f_wqos.endpoint().history_memory_policy =
        eprosima::fastrtps::rtps::MemoryManagementPolicy::PREALLOCATED_WITH_REALLOC_MEMORY_MODE;

#ifdef DAL_FASTDDS_DATA_SHARING_DISABLED
    f_wqos.data_sharing().off();
#endif

    DataReaderQos f_rqos;
    if (!response_reader_profile_name || strlen(response_reader_profile_name) == 0) {
        QosConverter::GetInstance()->ConvertDataReaderQosFromDalToFastdds(response_reader_qos,
                                                                          &f_rqos);
    } else {
        if (!ConfigManager::GetInstance()->getFastddsProfilePath().empty()) {
            try {
                dal_part_impl->CSSubscriber()->get_datareader_qos_from_profile(
                    response_reader_profile_name, f_rqos);
            }
            catch (...) {
                LOG_ERROR_WITH_LOCATION() << "get datareader qos from profile failed." << LOG_ENDL;
                QosConverter::GetInstance()->ConvertDataReaderQosFromDalToFastdds(
                    response_reader_qos, &f_rqos);
            }
        }
    }
    f_rqos.endpoint().history_memory_policy =
        eprosima::fastrtps::rtps::MemoryManagementPolicy::PREALLOCATED_WITH_REALLOC_MEMORY_MODE;

#ifdef DAL_FASTDDS_DATA_SHARING_DISABLED
    f_rqos.data_sharing().off();
#endif

    return nullptr;
}

dal_ret_t dal_domain_participant_delete_client(dal_domain_participant_t* participant,
                                               dal_client_t* client)
{
    return DAL_RETCODE_UNSUPPORTED;
}

dal_ret_t dal_client_send_request(dal_client_t* service, void* request)
{
    return DAL_RETCODE_UNSUPPORTED;
}
dal_ret_t dal_client_take_response(dal_client_t* service, void* response, bool* taken)
{
    return DAL_RETCODE_UNSUPPORTED;
}