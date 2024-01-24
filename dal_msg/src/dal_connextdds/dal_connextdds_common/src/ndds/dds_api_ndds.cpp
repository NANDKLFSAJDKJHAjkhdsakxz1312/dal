// Copyright 2020 Real-Time Innovations, Inc. (RTI)
//
// Copyleft 2024, Black Sesame Technologies
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

#include <string>
#include <map>
#include <vector>

#include "dal_msg/impl/cpp/key_value.hpp"

#include "dal_connextdds/type_support.hpp"
#include "dal_connextdds/dal_impl.hpp"


const char * const DAL_CONNEXTDDS_ID = "dal_connextdds";
const char * const DAL_CONNEXTDDS_SERIALIZATION_FORMAT = "cdr";




static std::map<std::string, std::vector<uint8_t>>
dal_connextdds_parse_map(uint8_t * const data, const DDS_Long data_len)
{
  std::vector<uint8_t> data_vec(data, data + data_len);
  std::map<std::string, std::vector<uint8_t>> map =
    dal::impl::cpp::parse_key_value(data_vec);
  return map;
}

static dal_msg_ret_t
dal_connextdds_get_user_data_key(
  const DDS_ParticipantBuiltinTopicData * const data,
  const std::string key,
  std::string & value,
  bool & found)
{
  found = false;
  uint8_t * const user_data =
    reinterpret_cast<uint8_t *>(
    DDS_OctetSeq_get_contiguous_buffer(&data->user_data.value));
  const DDS_Long user_data_len =
    DDS_OctetSeq_get_length(&data->user_data.value);
  if (nullptr == user_data || user_data_len == 0) {
    return DAL_RET_OK;
  }
  auto map = dal_connextdds_parse_map(user_data, user_data_len);
  auto name_found = map.find(key);
  if (name_found != map.end()) {
    value = std::string(name_found->second.begin(), name_found->second.end());
    found = true;
  }
  return DAL_RET_OK;
}