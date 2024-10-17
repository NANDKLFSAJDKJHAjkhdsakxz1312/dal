// generated from dalidl_generator_cpp/resource/idl__traits.hpp.em
// with input from dal_builtin:msg/DalDmaBufHeapInfo.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "dal_builtin/msg/dal_dma_buf_heap_info.hpp"


#ifndef DAL_BUILTIN__MSG__DETAIL__DAL_DMA_BUF_HEAP_INFO__TRAITS_HPP_
#define DAL_BUILTIN__MSG__DETAIL__DAL_DMA_BUF_HEAP_INFO__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "dal_builtin/msg/detail/dal_dma_buf_heap_info__struct.hpp"
#include "dal_msg/dalidl_runtime_cpp/traits.hpp"

namespace dal_builtin
{

namespace msg
{

inline void to_flow_style_yaml(
  const DalDmaBufHeapInfo & msg,
  std::ostream & out)
{
  out << "{";
  // member: event
  {
    out << "event: ";
    dalidl_generator_traits::value_to_yaml(msg.event, out);
    out << ", ";
  }

  // member: data
  {
    out << "data: ";
    dalidl_generator_traits::value_to_yaml(msg.data, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const DalDmaBufHeapInfo & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: event
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "event: ";
    dalidl_generator_traits::value_to_yaml(msg.event, out);
    out << "\n";
  }

  // member: data
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "data: ";
    dalidl_generator_traits::value_to_yaml(msg.data, out);
    out << "\n";
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const DalDmaBufHeapInfo & msg, bool use_flow_style = false)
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
  const dal_builtin::msg::DalDmaBufHeapInfo & msg,
  std::ostream & out, size_t indentation = 0)
{
  dal_builtin::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use dal_builtin::msg::to_yaml() instead")]]
inline std::string to_yaml(const dal_builtin::msg::DalDmaBufHeapInfo & msg)
{
  return dal_builtin::msg::to_yaml(msg);
}

template<>
inline const char * data_type<dal_builtin::msg::DalDmaBufHeapInfo>()
{
  return "dal_builtin::msg::DalDmaBufHeapInfo";
}

template<>
inline const char * name<dal_builtin::msg::DalDmaBufHeapInfo>()
{
  return "dal_builtin/msg/DalDmaBufHeapInfo";
}

template<>
struct has_fixed_size<dal_builtin::msg::DalDmaBufHeapInfo>
  : std::integral_constant<bool, false> {};

template<>
struct has_bounded_size<dal_builtin::msg::DalDmaBufHeapInfo>
  : std::integral_constant<bool, false> {};

template<>
struct is_message<dal_builtin::msg::DalDmaBufHeapInfo>
  : std::true_type {};

}  // namespace dalidl_generator_traits

#endif  // DAL_BUILTIN__MSG__DETAIL__DAL_DMA_BUF_HEAP_INFO__TRAITS_HPP_
