// generated from dalidl_generator_cpp/resource/idl__traits.hpp.em
// with input from my_package:msg/AllTypeUnder.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "my_package/msg/all_type_under.hpp"


#ifndef MY_PACKAGE__MSG__DETAIL__ALL_TYPE_UNDER__TRAITS_HPP_
#define MY_PACKAGE__MSG__DETAIL__ALL_TYPE_UNDER__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "my_package/msg/detail/all_type_under__struct.hpp"
#include "dal_msg/dalidl_runtime_cpp/traits.hpp"

namespace my_package
{

namespace msg
{

inline void to_flow_style_yaml(
  const AllTypeUnder & msg,
  std::ostream & out)
{
  out << "{";
  // member: name
  {
    out << "name: ";
    dalidl_generator_traits::value_to_yaml(msg.name, out);
    out << ", ";
  }

  // member: un_int_arr
  {
    if (msg.un_int_arr.size() == 0) {
      out << "un_int_arr: []";
    } else {
      out << "un_int_arr: [";
      size_t pending_items = msg.un_int_arr.size();
      for (auto item : msg.un_int_arr) {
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
  const AllTypeUnder & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: name
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "name: ";
    dalidl_generator_traits::value_to_yaml(msg.name, out);
    out << "\n";
  }

  // member: un_int_arr
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.un_int_arr.size() == 0) {
      out << "un_int_arr: []\n";
    } else {
      out << "un_int_arr:\n";
      for (auto item : msg.un_int_arr) {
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

inline std::string to_yaml(const AllTypeUnder & msg, bool use_flow_style = false)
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

}  // namespace my_package

namespace dalidl_generator_traits
{

[[deprecated("use my_package::msg::to_block_style_yaml() instead")]]
inline void to_yaml(
  const my_package::msg::AllTypeUnder & msg,
  std::ostream & out, size_t indentation = 0)
{
  my_package::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use my_package::msg::to_yaml() instead")]]
inline std::string to_yaml(const my_package::msg::AllTypeUnder & msg)
{
  return my_package::msg::to_yaml(msg);
}

template<>
inline const char * data_type<my_package::msg::AllTypeUnder>()
{
  return "my_package::msg::AllTypeUnder";
}

template<>
inline const char * name<my_package::msg::AllTypeUnder>()
{
  return "my_package/msg/AllTypeUnder";
}

template<>
struct has_fixed_size<my_package::msg::AllTypeUnder>
  : std::integral_constant<bool, false> {};

template<>
struct has_bounded_size<my_package::msg::AllTypeUnder>
  : std::integral_constant<bool, false> {};

template<>
struct is_message<my_package::msg::AllTypeUnder>
  : std::true_type {};

}  // namespace dalidl_generator_traits

#endif  // MY_PACKAGE__MSG__DETAIL__ALL_TYPE_UNDER__TRAITS_HPP_
