// generated from dalidl_generator_cpp/resource/idl__traits.hpp.em
// with input from dal_builtin:msg/DalDmaBufHeapRecvNotifyMsg.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "dal_builtin/msg/dal_dma_buf_heap_recv_notify_msg.hpp"


#ifndef DAL_BUILTIN__MSG__DETAIL__DAL_DMA_BUF_HEAP_RECV_NOTIFY_MSG__TRAITS_HPP_
#define DAL_BUILTIN__MSG__DETAIL__DAL_DMA_BUF_HEAP_RECV_NOTIFY_MSG__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "dal_builtin/msg/detail/dal_dma_buf_heap_recv_notify_msg__struct.hpp"
#include "dal_msg/dalidl_runtime_cpp/traits.hpp"

namespace dal_builtin
{

namespace msg
{

inline void to_flow_style_yaml(
  const DalDmaBufHeapRecvNotifyMsg & msg,
  std::ostream & out)
{
  out << "{";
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
  const DalDmaBufHeapRecvNotifyMsg & msg,
  std::ostream & out, size_t indentation = 0)
{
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

inline std::string to_yaml(const DalDmaBufHeapRecvNotifyMsg & msg, bool use_flow_style = false)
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
  const dal_builtin::msg::DalDmaBufHeapRecvNotifyMsg & msg,
  std::ostream & out, size_t indentation = 0)
{
  dal_builtin::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use dal_builtin::msg::to_yaml() instead")]]
inline std::string to_yaml(const dal_builtin::msg::DalDmaBufHeapRecvNotifyMsg & msg)
{
  return dal_builtin::msg::to_yaml(msg);
}

template<>
inline const char * data_type<dal_builtin::msg::DalDmaBufHeapRecvNotifyMsg>()
{
  return "dal_builtin::msg::DalDmaBufHeapRecvNotifyMsg";
}

template<>
inline const char * name<dal_builtin::msg::DalDmaBufHeapRecvNotifyMsg>()
{
  return "dal_builtin/msg/DalDmaBufHeapRecvNotifyMsg";
}

template<>
struct has_fixed_size<dal_builtin::msg::DalDmaBufHeapRecvNotifyMsg>
  : std::integral_constant<bool, true> {};

template<>
struct has_bounded_size<dal_builtin::msg::DalDmaBufHeapRecvNotifyMsg>
  : std::integral_constant<bool, true> {};

template<>
struct is_message<dal_builtin::msg::DalDmaBufHeapRecvNotifyMsg>
  : std::true_type {};

}  // namespace dalidl_generator_traits

#endif  // DAL_BUILTIN__MSG__DETAIL__DAL_DMA_BUF_HEAP_RECV_NOTIFY_MSG__TRAITS_HPP_
