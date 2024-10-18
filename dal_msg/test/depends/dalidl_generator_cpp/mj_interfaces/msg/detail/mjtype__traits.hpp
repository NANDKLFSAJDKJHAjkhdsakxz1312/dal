// generated from dalidl_generator_cpp/resource/idl__traits.hpp.em
// with input from mj_interfaces:msg/Mjtype.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "mj_interfaces/msg/mjtype.hpp"


#ifndef MJ_INTERFACES__MSG__DETAIL__MJTYPE__TRAITS_HPP_
#define MJ_INTERFACES__MSG__DETAIL__MJTYPE__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "mj_interfaces/msg/detail/mjtype__struct.hpp"
#include "dal_msg/dalidl_runtime_cpp/traits.hpp"

// Include directives for member types
// Member 'under'
#include "mj_interfaces/msg/detail/mjtypeunder__traits.hpp"

namespace mj_interfaces
{

namespace msg
{

inline void to_flow_style_yaml(
  const Mjtype & msg,
  std::ostream & out)
{
  out << "{";
  // member: bo
  {
    out << "bo: ";
    dalidl_generator_traits::value_to_yaml(msg.bo, out);
    out << ", ";
  }

  // member: by
  {
    out << "by: ";
    dalidl_generator_traits::character_value_to_yaml(msg.by, out);
    out << ", ";
  }

  // member: ch
  {
    out << "ch: ";
    dalidl_generator_traits::value_to_yaml(msg.ch, out);
    out << ", ";
  }

  // member: f32
  {
    out << "f32: ";
    dalidl_generator_traits::value_to_yaml(msg.f32, out);
    out << ", ";
  }

  // member: f64
  {
    out << "f64: ";
    dalidl_generator_traits::value_to_yaml(msg.f64, out);
    out << ", ";
  }

  // member: i8
  {
    out << "i8: ";
    dalidl_generator_traits::value_to_yaml(msg.i8, out);
    out << ", ";
  }

  // member: i16
  {
    out << "i16: ";
    dalidl_generator_traits::value_to_yaml(msg.i16, out);
    out << ", ";
  }

  // member: i32
  {
    out << "i32: ";
    dalidl_generator_traits::value_to_yaml(msg.i32, out);
    out << ", ";
  }

  // member: i64
  {
    out << "i64: ";
    dalidl_generator_traits::value_to_yaml(msg.i64, out);
    out << ", ";
  }

  // member: u8
  {
    out << "u8: ";
    dalidl_generator_traits::value_to_yaml(msg.u8, out);
    out << ", ";
  }

  // member: u16
  {
    out << "u16: ";
    dalidl_generator_traits::value_to_yaml(msg.u16, out);
    out << ", ";
  }

  // member: u32
  {
    out << "u32: ";
    dalidl_generator_traits::value_to_yaml(msg.u32, out);
    out << ", ";
  }

  // member: u64
  {
    out << "u64: ";
    dalidl_generator_traits::value_to_yaml(msg.u64, out);
    out << ", ";
  }

  // member: str
  {
    out << "str: ";
    dalidl_generator_traits::value_to_yaml(msg.str, out);
    out << ", ";
  }

  // member: up_to_ten_ch_str
  {
    out << "up_to_ten_ch_str: ";
    dalidl_generator_traits::value_to_yaml(msg.up_to_ten_ch_str, out);
    out << ", ";
  }

  // member: unbound_int_arr
  {
    if (msg.unbound_int_arr.size() == 0) {
      out << "unbound_int_arr: []";
    } else {
      out << "unbound_int_arr: [";
      size_t pending_items = msg.unbound_int_arr.size();
      for (auto item : msg.unbound_int_arr) {
        dalidl_generator_traits::value_to_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
    out << ", ";
  }

  // member: five_int_arr
  {
    if (msg.five_int_arr.size() == 0) {
      out << "five_int_arr: []";
    } else {
      out << "five_int_arr: [";
      size_t pending_items = msg.five_int_arr.size();
      for (auto item : msg.five_int_arr) {
        dalidl_generator_traits::value_to_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
    out << ", ";
  }

  // member: up_to_five_int_arr
  {
    if (msg.up_to_five_int_arr.size() == 0) {
      out << "up_to_five_int_arr: []";
    } else {
      out << "up_to_five_int_arr: [";
      size_t pending_items = msg.up_to_five_int_arr.size();
      for (auto item : msg.up_to_five_int_arr) {
        dalidl_generator_traits::value_to_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
    out << ", ";
  }

  // member: up_to_five_unbounded_strings
  {
    if (msg.up_to_five_unbounded_strings.size() == 0) {
      out << "up_to_five_unbounded_strings: []";
    } else {
      out << "up_to_five_unbounded_strings: [";
      size_t pending_items = msg.up_to_five_unbounded_strings.size();
      for (auto item : msg.up_to_five_unbounded_strings) {
        dalidl_generator_traits::value_to_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
    out << ", ";
  }

  // member: unbounded_array_of_strings_up_to_ten_characters_each
  {
    if (msg.unbounded_array_of_strings_up_to_ten_characters_each.size() == 0) {
      out << "unbounded_array_of_strings_up_to_ten_characters_each: []";
    } else {
      out << "unbounded_array_of_strings_up_to_ten_characters_each: [";
      size_t pending_items = msg.unbounded_array_of_strings_up_to_ten_characters_each.size();
      for (auto item : msg.unbounded_array_of_strings_up_to_ten_characters_each) {
        dalidl_generator_traits::value_to_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
    out << ", ";
  }

  // member: up_to_five_strings_up_to_ten_characters_each
  {
    if (msg.up_to_five_strings_up_to_ten_characters_each.size() == 0) {
      out << "up_to_five_strings_up_to_ten_characters_each: []";
    } else {
      out << "up_to_five_strings_up_to_ten_characters_each: [";
      size_t pending_items = msg.up_to_five_strings_up_to_ten_characters_each.size();
      for (auto item : msg.up_to_five_strings_up_to_ten_characters_each) {
        dalidl_generator_traits::value_to_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
    out << ", ";
  }

  // member: under
  {
    out << "under: ";
    to_flow_style_yaml(msg.under, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const Mjtype & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: bo
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "bo: ";
    dalidl_generator_traits::value_to_yaml(msg.bo, out);
    out << "\n";
  }

  // member: by
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "by: ";
    dalidl_generator_traits::character_value_to_yaml(msg.by, out);
    out << "\n";
  }

  // member: ch
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "ch: ";
    dalidl_generator_traits::value_to_yaml(msg.ch, out);
    out << "\n";
  }

  // member: f32
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "f32: ";
    dalidl_generator_traits::value_to_yaml(msg.f32, out);
    out << "\n";
  }

  // member: f64
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "f64: ";
    dalidl_generator_traits::value_to_yaml(msg.f64, out);
    out << "\n";
  }

  // member: i8
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "i8: ";
    dalidl_generator_traits::value_to_yaml(msg.i8, out);
    out << "\n";
  }

  // member: i16
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "i16: ";
    dalidl_generator_traits::value_to_yaml(msg.i16, out);
    out << "\n";
  }

  // member: i32
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "i32: ";
    dalidl_generator_traits::value_to_yaml(msg.i32, out);
    out << "\n";
  }

  // member: i64
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "i64: ";
    dalidl_generator_traits::value_to_yaml(msg.i64, out);
    out << "\n";
  }

  // member: u8
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "u8: ";
    dalidl_generator_traits::value_to_yaml(msg.u8, out);
    out << "\n";
  }

  // member: u16
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "u16: ";
    dalidl_generator_traits::value_to_yaml(msg.u16, out);
    out << "\n";
  }

  // member: u32
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "u32: ";
    dalidl_generator_traits::value_to_yaml(msg.u32, out);
    out << "\n";
  }

  // member: u64
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "u64: ";
    dalidl_generator_traits::value_to_yaml(msg.u64, out);
    out << "\n";
  }

  // member: str
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "str: ";
    dalidl_generator_traits::value_to_yaml(msg.str, out);
    out << "\n";
  }

  // member: up_to_ten_ch_str
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "up_to_ten_ch_str: ";
    dalidl_generator_traits::value_to_yaml(msg.up_to_ten_ch_str, out);
    out << "\n";
  }

  // member: unbound_int_arr
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.unbound_int_arr.size() == 0) {
      out << "unbound_int_arr: []\n";
    } else {
      out << "unbound_int_arr:\n";
      for (auto item : msg.unbound_int_arr) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "- ";
        dalidl_generator_traits::value_to_yaml(item, out);
        out << "\n";
      }
    }
  }

  // member: five_int_arr
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.five_int_arr.size() == 0) {
      out << "five_int_arr: []\n";
    } else {
      out << "five_int_arr:\n";
      for (auto item : msg.five_int_arr) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "- ";
        dalidl_generator_traits::value_to_yaml(item, out);
        out << "\n";
      }
    }
  }

  // member: up_to_five_int_arr
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.up_to_five_int_arr.size() == 0) {
      out << "up_to_five_int_arr: []\n";
    } else {
      out << "up_to_five_int_arr:\n";
      for (auto item : msg.up_to_five_int_arr) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "- ";
        dalidl_generator_traits::value_to_yaml(item, out);
        out << "\n";
      }
    }
  }

  // member: up_to_five_unbounded_strings
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.up_to_five_unbounded_strings.size() == 0) {
      out << "up_to_five_unbounded_strings: []\n";
    } else {
      out << "up_to_five_unbounded_strings:\n";
      for (auto item : msg.up_to_five_unbounded_strings) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "- ";
        dalidl_generator_traits::value_to_yaml(item, out);
        out << "\n";
      }
    }
  }

  // member: unbounded_array_of_strings_up_to_ten_characters_each
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.unbounded_array_of_strings_up_to_ten_characters_each.size() == 0) {
      out << "unbounded_array_of_strings_up_to_ten_characters_each: []\n";
    } else {
      out << "unbounded_array_of_strings_up_to_ten_characters_each:\n";
      for (auto item : msg.unbounded_array_of_strings_up_to_ten_characters_each) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "- ";
        dalidl_generator_traits::value_to_yaml(item, out);
        out << "\n";
      }
    }
  }

  // member: up_to_five_strings_up_to_ten_characters_each
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.up_to_five_strings_up_to_ten_characters_each.size() == 0) {
      out << "up_to_five_strings_up_to_ten_characters_each: []\n";
    } else {
      out << "up_to_five_strings_up_to_ten_characters_each:\n";
      for (auto item : msg.up_to_five_strings_up_to_ten_characters_each) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "- ";
        dalidl_generator_traits::value_to_yaml(item, out);
        out << "\n";
      }
    }
  }

  // member: under
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "under:\n";
    to_block_style_yaml(msg.under, out, indentation + 2);
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const Mjtype & msg, bool use_flow_style = false)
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
  const mj_interfaces::msg::Mjtype & msg,
  std::ostream & out, size_t indentation = 0)
{
  mj_interfaces::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use mj_interfaces::msg::to_yaml() instead")]]
inline std::string to_yaml(const mj_interfaces::msg::Mjtype & msg)
{
  return mj_interfaces::msg::to_yaml(msg);
}

template<>
inline const char * data_type<mj_interfaces::msg::Mjtype>()
{
  return "mj_interfaces::msg::Mjtype";
}

template<>
inline const char * name<mj_interfaces::msg::Mjtype>()
{
  return "mj_interfaces/msg/Mjtype";
}

template<>
struct has_fixed_size<mj_interfaces::msg::Mjtype>
  : std::integral_constant<bool, false> {};

template<>
struct has_bounded_size<mj_interfaces::msg::Mjtype>
  : std::integral_constant<bool, false> {};

template<>
struct is_message<mj_interfaces::msg::Mjtype>
  : std::true_type {};

}  // namespace dalidl_generator_traits

#endif  // MJ_INTERFACES__MSG__DETAIL__MJTYPE__TRAITS_HPP_
