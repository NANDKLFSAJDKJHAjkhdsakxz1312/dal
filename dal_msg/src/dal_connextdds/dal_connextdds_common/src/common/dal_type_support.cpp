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

#include <string.h>
#include <string>

#include "dal_connextdds/type_support.hpp"

#include "dal_connextdds/dal_impl.hpp"

static uint32_t
DAL_Connext_RequestReplyMapping_Basic_serialized_size_max(
  DAL_Connext_MessageTypeSupport * const type_support)
{
  // This function returns the max serialized size of the request header assuming
  // that the starting byte is "aligned" (for XCDR that means on a 4-byte boundary).
  // In order to support computation of this size from an unaligned starting
  // point, the logic would have to be extended to take into account possible
  // padding occurring before aligned members (e.g. sequence number,
  // string length), and the formal parameters would need to include an
  // "initial alignment" (similar to Connext's TypePlugin::get_serialized_size_max).
  // We return an "aligned size" to make sure we take into account any possible
  // padding that might be required to match the alignment of the first member
  // in the data payload. We align the output to 8-byte boundary.
  uint32_t result = 0;

  if (type_support->ctx()->cyclone_compatible) {
    /**
     * Cyclone uses a custom request header:
     * struct cdds_request_header_t
     * {
     *   uint64_t guid;
     *   int64_t seq;
     * };
     */
    result += 8 /* GUID */ + 8 /* SN */;
  } else {
    /**
     * Add request header to the serialized buffer:
     * struct SampleIdentity {
     *   GUID_t writer_guid;
     *   SequenceNumber_t sequence_number;
     * };
     * enum RemoteExceptionCode_t {
     *   REMOTE_EX_OK,
     *   ...
     * };
     * typedef string<255> InstanceName;
     * struct RequestHeader {
     *   SampleIndentity_t requestId;
     *   InstanceName instanceName;
     * };
     * struct ReplyHeader {
     *   dds::SampleIdentity relatedRequestId;
     *   dds::rpc::RemoteExceptionCode_t remoteEx;
     * };
     */
    static const uint32_t sample_identity_size = 16 /* GUID */ + 8 /* SN */;
    static const uint32_t instance_name_size =
      4 /* str_len */ + 1 /* nul */ + 3 /* possible padding */;
    static const uint32_t header_req_size = sample_identity_size + instance_name_size;
    static const uint32_t header_rep_size =
      sample_identity_size + 4 /* ex */ + 4 /* padding */;

    if (type_support->message_type() == DAL_CONNEXT_MESSAGE_REQUEST) {
      result += header_req_size;
    } else if (type_support->message_type() == DAL_CONNEXT_MESSAGE_REPLY) {
      result += header_rep_size;
    }
  }

  return result;
}
/******************************************************************************
 * DAL_Connext_MessageTypeSupport
 ******************************************************************************/

DAL_Connext_MessageTypeSupport::DAL_Connext_MessageTypeSupport(
  const DAL_Connext_MessageType message_type,
  const dalidl_message_type_support_t * const type_supports,
  const char * const type_name,
  dal_context_impl_t * const ctx)
: _type_support_fastrtps(
    DAL_Connext_MessageTypeSupport::get_type_support_fastrtps(
      type_supports)),
  _unbounded(false),
  _empty(false),
  _serialized_size_max(0),
  _type_name(),
  _message_type(message_type),
  _ctx(ctx)
{
  if (this->_type_support_fastrtps == nullptr) {
    throw std::runtime_error("FastRTPS type support not found");
  }
  auto callbacks = this->callbacks_fastrtps();

  switch (this->_message_type) {
    case DAL_CONNEXT_MESSAGE_USERDATA:
      {
        this->_type_name = dal_connextdds_create_type_name(callbacks);
        break;
      }
    case DAL_CONNEXT_MESSAGE_REQUEST:
    case DAL_CONNEXT_MESSAGE_REPLY:
      {
        DAL_CONNEXT_ASSERT(type_name != nullptr)
        this->_type_name = type_name;
        break;
      }
    default:
      // should never get here
      break;
  }

  DAL_Connext_MessageTypeSupport::type_info(
    this->_type_support_fastrtps,
    this->_serialized_size_max,
    this->_unbounded,
    this->_empty);

  // if (this->type_requestreply() &&
  //   this->_ctx->request_reply_mapping == DAL_Connext_RequestReplyMapping::Basic)
  // {
  //   this->_serialized_size_max +=
  //     DAL_Connext_RequestReplyMapping_Basic_serialized_size_max(this);
  // }

  DAL_CONNEXT_LOG_DEBUG_A(
    "[type support] new %s: "
    "type.unbounded=%d, "
    "type.empty=%d, "
    "type.serialized_size_max=%u, "
    "type.reqreply=%d",
    this->type_name(),
    this->_unbounded,
    this->_empty,
    this->_serialized_size_max,
    this->type_requestreply())
}

dal_msg_ret_t DAL_Connext_MessageTypeSupport::serialize(
  const void * const ros_msg,
  dcutils_uint8_array_t * const to_buffer)
{
  auto callbacks =
    static_cast<const message_type_support_callbacks_t *>(
    this->_type_support_fastrtps->data);

  eprosima::fastcdr::FastBuffer cdr_buffer(
    reinterpret_cast<char *>(to_buffer->buffer),
    to_buffer->buffer_capacity);
  eprosima::fastcdr::Cdr cdr_stream(
    cdr_buffer,
    eprosima::fastcdr::Cdr::DEFAULT_ENDIAN,
    eprosima::fastcdr::CdrVersion::XCDRv1);
  cdr_stream.set_encoding_flag(
    eprosima::fastcdr::EncodingAlgorithmFlag::PLAIN_CDR);

  DAL_CONNEXT_LOG_TRACE_A(
    "[type support] %s serialize: "
    "type.unbounded=%d, "
    "type.empty=%d, "
    "type.serialized_size_max=%u, "
    "buffer.capacity=%lu",
    this->_type_name.c_str(),
    this->_unbounded,
    this->_empty,
    this->_serialized_size_max,
    to_buffer->buffer_capacity)

  const void * payload = ros_msg;

  try {
    cdr_stream.serialize_encapsulation();

    // if (this->type_requestreply()) {
    //   const DAL_Connext_RequestReplyMessage * const rr_msg =
    //     reinterpret_cast<const DAL_Connext_RequestReplyMessage *>(ros_msg);
    //   payload = rr_msg->payload;


    //   if (this->_ctx->request_reply_mapping == DAL_Connext_RequestReplyMapping::Basic) {
    //     // encode the request's sequence number and originator's guid as a
    //     // header to the data payload
    //     dal_msg_ret_t head_rc = DAL_Connext_RequestReplyMapping_Basic_serialize(
    //       this, cdr_stream, rr_msg);
    //     if (DAL_RET_OK != head_rc) {
    //       return head_rc;
    //     }
    //   }
    // }

    if (!this->_empty) {
      try {
        if (!callbacks->cdr_serialize(payload, cdr_stream)) {
          return DAL_RET_ERROR;
        }
      } catch (const std::exception & exc) {
        DAL_CONNEXT_LOG_ERROR_A_SET(
          "Failed to serialize %s sample: %s",
          this->type_name(), exc.what())
        return DAL_RET_ERROR;
      } catch (...) {
        DAL_CONNEXT_LOG_ERROR_A_SET(
          "Failed to serialize %s sample",
          this->type_name())
        return DAL_RET_ERROR;
      }
    } else {
      /* Serialize a dummy byte */
      cdr_stream << (uint8_t)0;
    }
  } catch (const std::exception & exc) {
    DAL_CONNEXT_LOG_ERROR_A_SET(
      "Failed to serialize %s sample: %s", this->type_name(), exc.what())
    return DAL_RET_ERROR;
  } catch (...) {
    DAL_CONNEXT_LOG_ERROR_A_SET("Failed to serialize %s sample", this->type_name())
    return DAL_RET_ERROR;
  }

  to_buffer->buffer_length = cdr_stream.get_serialized_data_length();

  DAL_CONNEXT_LOG_DEBUG_A(
    "[type support] %s serialized: "
    "buffer.length=%lu",
    this->_type_name.c_str(),
    to_buffer->buffer_length)

  return DAL_RET_OK;
}

dal_msg_ret_t
DAL_Connext_MessageTypeSupport::deserialize(
  void * const ros_msg,
  const dcutils_uint8_array_t * const from_buffer,
  size_t & size_out,
  const bool header_only)
{
  auto callbacks =
    static_cast<const message_type_support_callbacks_t *>(
    this->_type_support_fastrtps->data);

  eprosima::fastcdr::FastBuffer cdr_buffer(
    reinterpret_cast<char *>(from_buffer->buffer),
    from_buffer->buffer_length);
  eprosima::fastcdr::Cdr cdr_stream(
    cdr_buffer,
    eprosima::fastcdr::Cdr::DEFAULT_ENDIAN,
    eprosima::fastcdr::CdrVersion::XCDRv1);

  DAL_CONNEXT_LOG_TRACE_A(
    "[type support] %s deserialize: "
    "sample=%p, "
    "type.unbounded=%d, "
    "type.empty=%d, "
    "type.serialized_size_max=%u, "
    "buffer.length=%lu, "
    "buffer.capacity=%lu",
    this->type_name(),
    ros_msg,
    this->_unbounded,
    this->_empty,
    this->_serialized_size_max,
    from_buffer->buffer_length,
    from_buffer->buffer_capacity)

  void * payload = ros_msg;

  // This function is only called with (header_only == true) when used by
  // a request/reply endpoint using the "basic" mapping.
  if (header_only &&
    (!this->type_requestreply() ||
    this->_ctx->request_reply_mapping != DAL_Connext_RequestReplyMapping::Basic))
  {
    DAL_CONNEXT_LOG_ERROR_A_SET(
      "header_only used on non-request/reply or without basic mapping: %s",
      this->type_name())
    return DAL_RET_ERROR;
  }

  try {
    cdr_stream.read_encapsulation();

    // if (this->type_requestreply()) {
    //   DAL_Connext_RequestReplyMessage * const rr_msg =
    //     reinterpret_cast<DAL_Connext_RequestReplyMessage *>(ros_msg);

    //   payload = reinterpret_cast<void *>(rr_msg->payload);

    //   if (this->_ctx->request_reply_mapping == DAL_Connext_RequestReplyMapping::Basic) {
    //     dal_msg_ret_t head_rc = DAL_Connext_RequestReplyMapping_Basic_deserialize(
    //       this, cdr_stream, rr_msg);
    //     if (DAL_RET_OK != head_rc) {
    //       return head_rc;
    //     }
    //     if (header_only) {
    //       return DAL_RET_OK;
    //     }
    //   }
    // }

    if (!this->_empty) {
      try {
        if (!callbacks->cdr_deserialize(cdr_stream, payload)) {
          return DAL_RET_ERROR;
        }
      } catch (const std::exception & exc) {
        DAL_CONNEXT_LOG_ERROR_A_SET(
          "Failed to deserialize %s sample: %s", this->type_name(), exc.what())
        return DAL_RET_ERROR;
      } catch (...) {
        DAL_CONNEXT_LOG_ERROR_A_SET(
          "Failed to deserialize %s sample",
          this->type_name())
        return DAL_RET_ERROR;
      }
    } else {
      /* Consume dummy byte */
      uint8_t dummy = 0;
      cdr_stream >> dummy;
      UNUSED_ARG(dummy);
    }
  } catch (const std::exception & exc) {
    DAL_CONNEXT_LOG_ERROR_A_SET(
      "Failed to deserialize %s sample: %s", this->type_name(), exc.what())
    return DAL_RET_ERROR;
  } catch (...) {
    DAL_CONNEXT_LOG_ERROR_A_SET("Failed to deserialize %s sample", this->type_name())
    return DAL_RET_ERROR;
  }

  size_out = cdr_stream.get_serialized_data_length();

  DAL_CONNEXT_LOG_DEBUG_A(
    "[type support] %s deserialized: "
    "consumed=%lu",
    this->_type_name.c_str(),
    size_out)

  return DAL_RET_OK;
}


uint32_t DAL_Connext_MessageTypeSupport::serialized_size_max(
  const void * const ros_msg,
  const bool include_encapsulation)
{
  /* Include size of encapsulation header in message's serialized size */
  uint32_t serialized_size = 0;

  if (include_encapsulation) {
    serialized_size +=
      DAL_Connext_MessageTypeSupport::ENCAPSULATION_HEADER_SIZE;
  }

  auto callbacks =
    static_cast<const message_type_support_callbacks_t *>(
    this->_type_support_fastrtps->data);


  if (!this->_unbounded) {
    serialized_size += this->_serialized_size_max;
  } else {
    const void * payload = ros_msg;
    // if (this->type_requestreply()) {
    //   const DAL_Connext_RequestReplyMessage * rr_msg =
    //     reinterpret_cast<const DAL_Connext_RequestReplyMessage *>(ros_msg);
    //   payload = rr_msg->payload;
    // }
    serialized_size += callbacks->get_serialized_size(payload);
    if (this->type_requestreply() &&
      this->_ctx->request_reply_mapping == DAL_Connext_RequestReplyMapping::Basic)
    {
      /* Add request header to serialized payload */
      serialized_size +=
        DAL_Connext_RequestReplyMapping_Basic_serialized_size_max(this);
    }
    DAL_CONNEXT_LOG_TRACE_A(
      "[type support] %s serialized size_MAX: %u",
      this->type_name(), serialized_size)
  }

  return serialized_size;
}

const dalidl_message_type_support_t *
DAL_Connext_MessageTypeSupport::get_type_support_fastrtps(
  const dalidl_message_type_support_t * const type_supports)
{
  const dalidl_message_type_support_t * type_support =
    get_message_typesupport_handle(
    type_supports, DAL_FASTRTPS_CPP_TYPESUPPORT_C);
  if (nullptr == type_support) {
    // Reset error string since this is not (yet) an error
    // (see https://github.com/ros2/dalidl_typesupport/pull/102)
    dcutils_error_string_t prev_error_string = dcutils_get_error_string();
    dcutils_reset_error();

    type_support = get_message_typesupport_handle(
      type_supports, DAL_FASTRTPS_CPP_TYPESUPPORT_CPP);
    if (nullptr == type_support) {
      dcutils_error_string_t error_string = dcutils_get_error_string();
      dcutils_reset_error();

      DAL_CONNEXT_LOG_ERROR_A_SET(
        "failed to load required fastrtps message type support. \n"
        "Received these errors:\n"
        "C: '%s'\n"
        "CPP: '%s'",
        prev_error_string.str,
        error_string.str);
    }
  }
  return type_support;
}

const dalidl_message_type_support_t *
DAL_Connext_MessageTypeSupport::get_type_support_intro(
  const dalidl_message_type_support_t * const type_supports,
  bool & cpp_version)
{
  const dalidl_message_type_support_t * type_support =
    get_message_typesupport_handle(
    type_supports, dalidl_typesupport_introspection_c__identifier);
  if (nullptr == type_support) {
    // Reset error string since this is not (yet) an error
    // (see https://github.com/ros2/dalidl_typesupport/pull/102)
    dcutils_error_string_t prev_error_string = dcutils_get_error_string();
    dcutils_reset_error();

    type_support =
      get_message_typesupport_handle(
      type_supports,
      dalidl_typesupport_introspection_cpp::typesupport_identifier);
    if (nullptr != type_support) {
      cpp_version = true;
    } else {
      dcutils_error_string_t error_string = dcutils_get_error_string();
      dcutils_reset_error();

      DAL_CONNEXT_LOG_ERROR_A_SET(
        "failed to load required introspection message type support. \n"
        "Received these errors:\n"
        "C: '%s'\n"
        "CPP: '%s'",
        prev_error_string.str,
        error_string.str);
    }
  } else {
    cpp_version = false;
  }
  return type_support;
}

void DAL_Connext_MessageTypeSupport::type_info(
  const dalidl_message_type_support_t * const type_support,
  uint32_t & serialized_size_max,
  bool & unbounded,
  bool & empty)
{
  serialized_size_max = 0;
  unbounded = false;
  empty = false;

  auto callbacks =
    static_cast<const message_type_support_callbacks_t *>(type_support->data);

  /* The fastrtps type support sets full_bounded to false if unbounded,
     but assumes full_bounded == true by default */
  bool full_bounded = true;

#ifdef DALIDL_TYPESUPPORT_FASTRTPS_HAS_PLAIN_TYPES
  char bounds_info;
  serialized_size_max =
    static_cast<uint32_t>(callbacks->max_serialized_size(bounds_info));
  full_bounded = 0 != (bounds_info & DALIDL_TYPESUPPORT_FASTRTPS_BOUNDED_TYPE);
#else
  serialized_size_max =
    static_cast<uint32_t>(callbacks->max_serialized_size(full_bounded));
#endif

  unbounded = !full_bounded;

  if (full_bounded && serialized_size_max == 0) {
    /* Empty message */
    empty = true;
    serialized_size_max = 1;
  }

  /* add encapsulation size to static serialized_size_max */
  serialized_size_max +=
    DAL_Connext_MessageTypeSupport::ENCAPSULATION_HEADER_SIZE;
}





dal_msg_ret_t
DAL_Connext_Message_initialize(
  DAL_Connext_Message * const self,
  DAL_Connext_MessageTypeSupport * const type_support,
  const size_t data_buffer_size)
{
  const dcutils_allocator_t allocator = dcutils_get_default_allocator();

  self->user_data = nullptr;
  self->serialized = false;
  self->type_support = type_support;

  if (DCUTILS_RET_OK !=
    dcutils_uint8_array_init(&self->data_buffer, data_buffer_size, &allocator))
  {
    DAL_CONNEXT_LOG_ERROR_A_SET(
      "failed to initialize message buffer: size=%lu",
      data_buffer_size)
    return DAL_RET_ERROR;
  }

  return DAL_RET_OK;
}

void
DAL_Connext_Message_finalize(DAL_Connext_Message * const self)
{
  if (DCUTILS_RET_OK != dcutils_uint8_array_fini(&self->data_buffer)) {
    DAL_CONNEXT_LOG_ERROR_SET("failed to finalize uint8 array")
  }
}
