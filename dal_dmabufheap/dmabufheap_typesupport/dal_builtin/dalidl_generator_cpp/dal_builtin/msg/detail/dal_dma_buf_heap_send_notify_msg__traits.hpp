// generated from dalidl_generator_cpp/resource/idl__traits.hpp.em
// with input from dal_builtin:msg/DalDmaBufHeapSendNotifyMsg.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "dal_builtin/msg/dal_dma_buf_heap_send_notify_msg.hpp"


#ifndef DAL_BUILTIN__MSG__DETAIL__DAL_DMA_BUF_HEAP_SEND_NOTIFY_MSG__TRAITS_HPP_
#define DAL_BUILTIN__MSG__DETAIL__DAL_DMA_BUF_HEAP_SEND_NOTIFY_MSG__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "dal_builtin/msg/detail/dal_dma_buf_heap_send_notify_msg__struct.hpp"
#include "dal_msg/dalidl_runtime_cpp/traits.hpp"

namespace dal_builtin
{

namespace msg
{

inline void to_flow_style_yaml(
  const DalDmaBufHeapSendNotifyMsg & msg,
  std::ostream & out)
{
  out << "{";
  // member: global_fd
  {
    out << "global_fd: ";
    dalidl_generator_traits::value_to_yaml(msg.global_fd, out);
    out << ", ";
  }

  // member: offset
  {
    out << "offset: ";
    dalidl_generator_traits::value_to_yaml(msg.offset, out);
    out << ", ";
  }

  // member: mmap_size
  {
    out << "mmap_size: ";
    dalidl_generator_traits::value_to_yaml(msg.mmap_size, out);
    out << ", ";
  }

  // member: msg_size
  {
    out << "msg_size: ";
    dalidl_generator_traits::value_to_yaml(msg.msg_size, out);
    out << ", ";
  }

  // member: index
  {
    out << "index: ";
    dalidl_generator_traits::value_to_yaml(msg.index, out);
    out << ", ";
  }

  // member: uuid
  {
    if (msg.uuid.size() == 0) {
      out << "uuid: []";
    } else {
      out << "uuid: [";
      size_t pending_items = msg.uuid.size();
      for (auto item : msg.uuid) {
        dalidl_generator_traits::value_to_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const DalDmaBufHeapSendNotifyMsg & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: global_fd
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "global_fd: ";
    dalidl_generator_traits::value_to_yaml(msg.global_fd, out);
    out << "\n";
  }

  // member: offset
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "offset: ";
    dalidl_generator_traits::value_to_yaml(msg.offset, out);
    out << "\n";
  }

  // member: mmap_size
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "mmap_size: ";
    dalidl_generator_traits::value_to_yaml(msg.mmap_size, out);
    out << "\n";
  }

  // member: msg_size
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "msg_size: ";
    dalidl_generator_traits::value_to_yaml(msg.msg_size, out);
    out << "\n";
  }

  // member: index
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "index: ";
    dalidl_generator_traits::value_to_yaml(msg.index, out);
    out << "\n";
  }

  // member: uuid
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.uuid.size() == 0) {
      out << "uuid: []\n";
    } else {
      out << "uuid:\n";
      for (auto item : msg.uuid) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "- ";
        dalidl_generator_traits::value_to_yaml(item, out);
        out << "\n";
      }
    }
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const DalDmaBufHeapSendNotifyMsg & msg, bool use_flow_style = false)
{
  std::ostringstream out;
  if (use_flow_style) {
    to_flow_style_yaml(msg, out);
  } else {
    to_block_style_yaml(msg, out);
  }
  return out.str();
}

}  // namespace msg

}  // namespace dal_builtin

namespace dalidl_generator_traits
{

[[deprecated("use dal_builtin::msg::to_block_style_yaml() instead")]]
inline void to_yaml(
  const dal_builtin::msg::DalDmaBufHeapSendNotifyMsg & msg,
  std::ostream & out, size_t indentation = 0)
{
  dal_builtin::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use dal_builtin::msg::to_yaml() instead")]]
inline std::string to_yaml(const dal_builtin::msg::DalDmaBufHeapSendNotifyMsg & msg)
{
  return dal_builtin::msg::to_yaml(msg);
}

template<>
inline const char * data_type<dal_builtin::msg::DalDmaBufHeapSendNotifyMsg>()
{
  return "dal_builtin::msg::DalDmaBufHeapSendNotifyMsg";
}

template<>
inline const char * name<dal_builtin::msg::DalDmaBufHeapSendNotifyMsg>()
{
  return "dal_builtin/msg/DalDmaBufHeapSendNotifyMsg";
}

template<>
struct has_fixed_size<dal_builtin::msg::DalDmaBufHeapSendNotifyMsg>
  : std::integral_constant<bool, true> {};

template<>
struct has_bounded_size<dal_builtin::msg::DalDmaBufHeapSendNotifyMsg>
  : std::integral_constant<bool, true> {};

template<>
struct is_message<dal_builtin::msg::DalDmaBufHeapSendNotifyMsg>
  : std::true_type {};

}  // namespace dalidl_generator_traits

#endif  // DAL_BUILTIN__MSG__DETAIL__DAL_DMA_BUF_HEAP_SEND_NOTIFY_MSG__TRAITS_HPP_
