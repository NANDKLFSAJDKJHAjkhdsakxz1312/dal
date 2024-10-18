// generated from dalidl_generator_cpp/resource/idl__traits.hpp.em
// with input from dal:msg/UnderlayMessage.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "dal/msg/underlay_message.hpp"


#ifndef DAL__MSG__DETAIL__UNDERLAY_MESSAGE__TRAITS_HPP_
#define DAL__MSG__DETAIL__UNDERLAY_MESSAGE__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "dal/msg/detail/underlay_message__struct.hpp"
#include "dal_msg/dalidl_runtime_cpp/traits.hpp"

namespace dal
{

namespace msg
{

inline void to_flow_style_yaml(
  const UnderlayMessage & msg,
  std::ostream & out)
{
  out << "{";
  // member: timestamp
  {
    out << "timestamp: ";
    dalidl_generator_traits::value_to_yaml(msg.timestamp, out);
    out << ", ";
  }

  // member: seq
  {
    out << "seq: ";
    dalidl_generator_traits::value_to_yaml(msg.seq, out);
    out << ", ";
  }

  // member: data
  {
    out << "data: ";
    dalidl_generator_traits::value_to_yaml(msg.data, out);
    out << ", ";
  }

  // member: datatype
  {
    out << "datatype: ";
    dalidl_generator_traits::value_to_yaml(msg.datatype, out);
    out << ", ";
  }

  // member: seq_num
  {
    out << "seq_num: ";
    dalidl_generator_traits::value_to_yaml(msg.seq_num, out);
    out << ", ";
  }

  // member: sender_id
  {
    out << "sender_id: ";
    dalidl_generator_traits::value_to_yaml(msg.sender_id, out);
    out << ", ";
  }

  // member: spare_id
  {
    out << "spare_id: ";
    dalidl_generator_traits::value_to_yaml(msg.spare_id, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const UnderlayMessage & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: timestamp
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "timestamp: ";
    dalidl_generator_traits::value_to_yaml(msg.timestamp, out);
    out << "\n";
  }

  // member: seq
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "seq: ";
    dalidl_generator_traits::value_to_yaml(msg.seq, out);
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

  // member: datatype
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "datatype: ";
    dalidl_generator_traits::value_to_yaml(msg.datatype, out);
    out << "\n";
  }

  // member: seq_num
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "seq_num: ";
    dalidl_generator_traits::value_to_yaml(msg.seq_num, out);
    out << "\n";
  }

  // member: sender_id
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "sender_id: ";
    dalidl_generator_traits::value_to_yaml(msg.sender_id, out);
    out << "\n";
  }

  // member: spare_id
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "spare_id: ";
    dalidl_generator_traits::value_to_yaml(msg.spare_id, out);
    out << "\n";
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const UnderlayMessage & msg, bool use_flow_style = false)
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

}  // namespace dal

namespace dalidl_generator_traits
{

[[deprecated("use dal::msg::to_block_style_yaml() instead")]]
inline void to_yaml(
  const dal::msg::UnderlayMessage & msg,
  std::ostream & out, size_t indentation = 0)
{
  dal::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use dal::msg::to_yaml() instead")]]
inline std::string to_yaml(const dal::msg::UnderlayMessage & msg)
{
  return dal::msg::to_yaml(msg);
}

template<>
inline const char * data_type<dal::msg::UnderlayMessage>()
{
  return "dal::msg::UnderlayMessage";
}

template<>
inline const char * name<dal::msg::UnderlayMessage>()
{
  return "dal/msg/UnderlayMessage";
}

template<>
struct has_fixed_size<dal::msg::UnderlayMessage>
  : std::integral_constant<bool, false> {};

template<>
struct has_bounded_size<dal::msg::UnderlayMessage>
  : std::integral_constant<bool, false> {};

template<>
struct is_message<dal::msg::UnderlayMessage>
  : std::true_type {};

}  // namespace dalidl_generator_traits

#endif  // DAL__MSG__DETAIL__UNDERLAY_MESSAGE__TRAITS_HPP_
