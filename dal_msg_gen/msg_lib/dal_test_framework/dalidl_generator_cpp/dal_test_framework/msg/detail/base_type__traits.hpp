// generated from dalidl_generator_cpp/resource/idl__traits.hpp.em
// with input from dal_test_framework:msg/BaseType.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "dal_test_framework/msg/base_type.hpp"


#ifndef DAL_TEST_FRAMEWORK__MSG__DETAIL__BASE_TYPE__TRAITS_HPP_
#define DAL_TEST_FRAMEWORK__MSG__DETAIL__BASE_TYPE__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "dal_test_framework/msg/detail/base_type__struct.hpp"
#include "dal_msg/dalidl_runtime_cpp/traits.hpp"

namespace dal_test_framework
{

namespace msg
{

inline void to_flow_style_yaml(
  const BaseType & msg,
  std::ostream & out)
{
  out << "{";
  // member: seq
  {
    out << "seq: ";
    dalidl_generator_traits::value_to_yaml(msg.seq, out);
    out << ", ";
  }

  // member: total
  {
    out << "total: ";
    dalidl_generator_traits::value_to_yaml(msg.total, out);
    out << ", ";
  }

  // member: writer_guid
  {
    if (msg.writer_guid.size() == 0) {
      out << "writer_guid: []";
    } else {
      out << "writer_guid: [";
      size_t pending_items = msg.writer_guid.size();
      for (auto item : msg.writer_guid) {
        dalidl_generator_traits::value_to_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
    out << ", ";
  }

  // member: writer_name
  {
    out << "writer_name: ";
    dalidl_generator_traits::value_to_yaml(msg.writer_name, out);
    out << ", ";
  }

  // member: timestamp
  {
    out << "timestamp: ";
    dalidl_generator_traits::value_to_yaml(msg.timestamp, out);
    out << ", ";
  }

  // member: content
  {
    out << "content: ";
    dalidl_generator_traits::value_to_yaml(msg.content, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const BaseType & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: seq
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "seq: ";
    dalidl_generator_traits::value_to_yaml(msg.seq, out);
    out << "\n";
  }

  // member: total
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "total: ";
    dalidl_generator_traits::value_to_yaml(msg.total, out);
    out << "\n";
  }

  // member: writer_guid
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.writer_guid.size() == 0) {
      out << "writer_guid: []\n";
    } else {
      out << "writer_guid:\n";
      for (auto item : msg.writer_guid) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "- ";
        dalidl_generator_traits::value_to_yaml(item, out);
        out << "\n";
      }
    }
  }

  // member: writer_name
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "writer_name: ";
    dalidl_generator_traits::value_to_yaml(msg.writer_name, out);
    out << "\n";
  }

  // member: timestamp
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "timestamp: ";
    dalidl_generator_traits::value_to_yaml(msg.timestamp, out);
    out << "\n";
  }

  // member: content
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "content: ";
    dalidl_generator_traits::value_to_yaml(msg.content, out);
    out << "\n";
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const BaseType & msg, bool use_flow_style = false)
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

}  // namespace dal_test_framework

namespace dalidl_generator_traits
{

[[deprecated("use dal_test_framework::msg::to_block_style_yaml() instead")]]
inline void to_yaml(
  const dal_test_framework::msg::BaseType & msg,
  std::ostream & out, size_t indentation = 0)
{
  dal_test_framework::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use dal_test_framework::msg::to_yaml() instead")]]
inline std::string to_yaml(const dal_test_framework::msg::BaseType & msg)
{
  return dal_test_framework::msg::to_yaml(msg);
}

template<>
inline const char * data_type<dal_test_framework::msg::BaseType>()
{
  return "dal_test_framework::msg::BaseType";
}

template<>
inline const char * name<dal_test_framework::msg::BaseType>()
{
  return "dal_test_framework/msg/BaseType";
}

template<>
struct has_fixed_size<dal_test_framework::msg::BaseType>
  : std::integral_constant<bool, false> {};

template<>
struct has_bounded_size<dal_test_framework::msg::BaseType>
  : std::integral_constant<bool, false> {};

template<>
struct is_message<dal_test_framework::msg::BaseType>
  : std::true_type {};

}  // namespace dalidl_generator_traits

#endif  // DAL_TEST_FRAMEWORK__MSG__DETAIL__BASE_TYPE__TRAITS_HPP_
