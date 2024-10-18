// generated from dalidl_generator_cpp/resource/idl__traits.hpp.em
// with input from mj_interfaces:msg/Mjtypeunder.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "mj_interfaces/msg/mjtypeunder.hpp"


#ifndef MJ_INTERFACES__MSG__DETAIL__MJTYPEUNDER__TRAITS_HPP_
#define MJ_INTERFACES__MSG__DETAIL__MJTYPEUNDER__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "mj_interfaces/msg/detail/mjtypeunder__struct.hpp"
#include "dal_msg/dalidl_runtime_cpp/traits.hpp"

namespace mj_interfaces
{

namespace msg
{

inline void to_flow_style_yaml(
  const Mjtypeunder & msg,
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
  const Mjtypeunder & msg,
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

inline std::string to_yaml(const Mjtypeunder & msg, bool use_flow_style = false)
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

}  // namespace mj_interfaces

namespace dalidl_generator_traits
{

[[deprecated("use mj_interfaces::msg::to_block_style_yaml() instead")]]
inline void to_yaml(
  const mj_interfaces::msg::Mjtypeunder & msg,
  std::ostream & out, size_t indentation = 0)
{
  mj_interfaces::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use mj_interfaces::msg::to_yaml() instead")]]
inline std::string to_yaml(const mj_interfaces::msg::Mjtypeunder & msg)
{
  return mj_interfaces::msg::to_yaml(msg);
}

template<>
inline const char * data_type<mj_interfaces::msg::Mjtypeunder>()
{
  return "mj_interfaces::msg::Mjtypeunder";
}

template<>
inline const char * name<mj_interfaces::msg::Mjtypeunder>()
{
  return "mj_interfaces/msg/Mjtypeunder";
}

template<>
struct has_fixed_size<mj_interfaces::msg::Mjtypeunder>
  : std::integral_constant<bool, false> {};

template<>
struct has_bounded_size<mj_interfaces::msg::Mjtypeunder>
  : std::integral_constant<bool, false> {};

template<>
struct is_message<mj_interfaces::msg::Mjtypeunder>
  : std::true_type {};

}  // namespace dalidl_generator_traits

#endif  // MJ_INTERFACES__MSG__DETAIL__MJTYPEUNDER__TRAITS_HPP_
