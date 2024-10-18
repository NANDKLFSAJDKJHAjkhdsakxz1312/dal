// generated from dalidl_generator_cpp/resource/idl__builder.hpp.em
// with input from mj_interfaces:msg/Mjtype.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "mj_interfaces/msg/mjtype.hpp"


#ifndef MJ_INTERFACES__MSG__DETAIL__MJTYPE__BUILDER_HPP_
#define MJ_INTERFACES__MSG__DETAIL__MJTYPE__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "mj_interfaces/msg/detail/mjtype__struct.hpp"
#include "dal_msg/dalidl_runtime_cpp/message_initialization.hpp"


namespace mj_interfaces
{

namespace msg
{

namespace builder
{

class Init_Mjtype_under
{
public:
  explicit Init_Mjtype_under(::mj_interfaces::msg::Mjtype & msg)
  : msg_(msg)
  {}
  ::mj_interfaces::msg::Mjtype under(::mj_interfaces::msg::Mjtype::_under_type arg)
  {
    msg_.under = std::move(arg);
    return std::move(msg_);
  }

private:
  ::mj_interfaces::msg::Mjtype msg_;
};

class Init_Mjtype_up_to_five_strings_up_to_ten_characters_each
{
public:
  explicit Init_Mjtype_up_to_five_strings_up_to_ten_characters_each(::mj_interfaces::msg::Mjtype & msg)
  : msg_(msg)
  {}
  Init_Mjtype_under up_to_five_strings_up_to_ten_characters_each(::mj_interfaces::msg::Mjtype::_up_to_five_strings_up_to_ten_characters_each_type arg)
  {
    msg_.up_to_five_strings_up_to_ten_characters_each = std::move(arg);
    return Init_Mjtype_under(msg_);
  }

private:
  ::mj_interfaces::msg::Mjtype msg_;
};

class Init_Mjtype_unbounded_array_of_strings_up_to_ten_characters_each
{
public:
  explicit Init_Mjtype_unbounded_array_of_strings_up_to_ten_characters_each(::mj_interfaces::msg::Mjtype & msg)
  : msg_(msg)
  {}
  Init_Mjtype_up_to_five_strings_up_to_ten_characters_each unbounded_array_of_strings_up_to_ten_characters_each(::mj_interfaces::msg::Mjtype::_unbounded_array_of_strings_up_to_ten_characters_each_type arg)
  {
    msg_.unbounded_array_of_strings_up_to_ten_characters_each = std::move(arg);
    return Init_Mjtype_up_to_five_strings_up_to_ten_characters_each(msg_);
  }

private:
  ::mj_interfaces::msg::Mjtype msg_;
};

class Init_Mjtype_up_to_five_unbounded_strings
{
public:
  explicit Init_Mjtype_up_to_five_unbounded_strings(::mj_interfaces::msg::Mjtype & msg)
  : msg_(msg)
  {}
  Init_Mjtype_unbounded_array_of_strings_up_to_ten_characters_each up_to_five_unbounded_strings(::mj_interfaces::msg::Mjtype::_up_to_five_unbounded_strings_type arg)
  {
    msg_.up_to_five_unbounded_strings = std::move(arg);
    return Init_Mjtype_unbounded_array_of_strings_up_to_ten_characters_each(msg_);
  }

private:
  ::mj_interfaces::msg::Mjtype msg_;
};

class Init_Mjtype_up_to_five_int_arr
{
public:
  explicit Init_Mjtype_up_to_five_int_arr(::mj_interfaces::msg::Mjtype & msg)
  : msg_(msg)
  {}
  Init_Mjtype_up_to_five_unbounded_strings up_to_five_int_arr(::mj_interfaces::msg::Mjtype::_up_to_five_int_arr_type arg)
  {
    msg_.up_to_five_int_arr = std::move(arg);
    return Init_Mjtype_up_to_five_unbounded_strings(msg_);
  }

private:
  ::mj_interfaces::msg::Mjtype msg_;
};

class Init_Mjtype_five_int_arr
{
public:
  explicit Init_Mjtype_five_int_arr(::mj_interfaces::msg::Mjtype & msg)
  : msg_(msg)
  {}
  Init_Mjtype_up_to_five_int_arr five_int_arr(::mj_interfaces::msg::Mjtype::_five_int_arr_type arg)
  {
    msg_.five_int_arr = std::move(arg);
    return Init_Mjtype_up_to_five_int_arr(msg_);
  }

private:
  ::mj_interfaces::msg::Mjtype msg_;
};

class Init_Mjtype_unbound_int_arr
{
public:
  explicit Init_Mjtype_unbound_int_arr(::mj_interfaces::msg::Mjtype & msg)
  : msg_(msg)
  {}
  Init_Mjtype_five_int_arr unbound_int_arr(::mj_interfaces::msg::Mjtype::_unbound_int_arr_type arg)
  {
    msg_.unbound_int_arr = std::move(arg);
    return Init_Mjtype_five_int_arr(msg_);
  }

private:
  ::mj_interfaces::msg::Mjtype msg_;
};

class Init_Mjtype_up_to_ten_ch_str
{
public:
  explicit Init_Mjtype_up_to_ten_ch_str(::mj_interfaces::msg::Mjtype & msg)
  : msg_(msg)
  {}
  Init_Mjtype_unbound_int_arr up_to_ten_ch_str(::mj_interfaces::msg::Mjtype::_up_to_ten_ch_str_type arg)
  {
    msg_.up_to_ten_ch_str = std::move(arg);
    return Init_Mjtype_unbound_int_arr(msg_);
  }

private:
  ::mj_interfaces::msg::Mjtype msg_;
};

class Init_Mjtype_str
{
public:
  explicit Init_Mjtype_str(::mj_interfaces::msg::Mjtype & msg)
  : msg_(msg)
  {}
  Init_Mjtype_up_to_ten_ch_str str(::mj_interfaces::msg::Mjtype::_str_type arg)
  {
    msg_.str = std::move(arg);
    return Init_Mjtype_up_to_ten_ch_str(msg_);
  }

private:
  ::mj_interfaces::msg::Mjtype msg_;
};

class Init_Mjtype_u64
{
public:
  explicit Init_Mjtype_u64(::mj_interfaces::msg::Mjtype & msg)
  : msg_(msg)
  {}
  Init_Mjtype_str u64(::mj_interfaces::msg::Mjtype::_u64_type arg)
  {
    msg_.u64 = std::move(arg);
    return Init_Mjtype_str(msg_);
  }

private:
  ::mj_interfaces::msg::Mjtype msg_;
};

class Init_Mjtype_u32
{
public:
  explicit Init_Mjtype_u32(::mj_interfaces::msg::Mjtype & msg)
  : msg_(msg)
  {}
  Init_Mjtype_u64 u32(::mj_interfaces::msg::Mjtype::_u32_type arg)
  {
    msg_.u32 = std::move(arg);
    return Init_Mjtype_u64(msg_);
  }

private:
  ::mj_interfaces::msg::Mjtype msg_;
};

class Init_Mjtype_u16
{
public:
  explicit Init_Mjtype_u16(::mj_interfaces::msg::Mjtype & msg)
  : msg_(msg)
  {}
  Init_Mjtype_u32 u16(::mj_interfaces::msg::Mjtype::_u16_type arg)
  {
    msg_.u16 = std::move(arg);
    return Init_Mjtype_u32(msg_);
  }

private:
  ::mj_interfaces::msg::Mjtype msg_;
};

class Init_Mjtype_u8
{
public:
  explicit Init_Mjtype_u8(::mj_interfaces::msg::Mjtype & msg)
  : msg_(msg)
  {}
  Init_Mjtype_u16 u8(::mj_interfaces::msg::Mjtype::_u8_type arg)
  {
    msg_.u8 = std::move(arg);
    return Init_Mjtype_u16(msg_);
  }

private:
  ::mj_interfaces::msg::Mjtype msg_;
};

class Init_Mjtype_i64
{
public:
  explicit Init_Mjtype_i64(::mj_interfaces::msg::Mjtype & msg)
  : msg_(msg)
  {}
  Init_Mjtype_u8 i64(::mj_interfaces::msg::Mjtype::_i64_type arg)
  {
    msg_.i64 = std::move(arg);
    return Init_Mjtype_u8(msg_);
  }

private:
  ::mj_interfaces::msg::Mjtype msg_;
};

class Init_Mjtype_i32
{
public:
  explicit Init_Mjtype_i32(::mj_interfaces::msg::Mjtype & msg)
  : msg_(msg)
  {}
  Init_Mjtype_i64 i32(::mj_interfaces::msg::Mjtype::_i32_type arg)
  {
    msg_.i32 = std::move(arg);
    return Init_Mjtype_i64(msg_);
  }

private:
  ::mj_interfaces::msg::Mjtype msg_;
};

class Init_Mjtype_i16
{
public:
  explicit Init_Mjtype_i16(::mj_interfaces::msg::Mjtype & msg)
  : msg_(msg)
  {}
  Init_Mjtype_i32 i16(::mj_interfaces::msg::Mjtype::_i16_type arg)
  {
    msg_.i16 = std::move(arg);
    return Init_Mjtype_i32(msg_);
  }

private:
  ::mj_interfaces::msg::Mjtype msg_;
};

class Init_Mjtype_i8
{
public:
  explicit Init_Mjtype_i8(::mj_interfaces::msg::Mjtype & msg)
  : msg_(msg)
  {}
  Init_Mjtype_i16 i8(::mj_interfaces::msg::Mjtype::_i8_type arg)
  {
    msg_.i8 = std::move(arg);
    return Init_Mjtype_i16(msg_);
  }

private:
  ::mj_interfaces::msg::Mjtype msg_;
};

class Init_Mjtype_f64
{
public:
  explicit Init_Mjtype_f64(::mj_interfaces::msg::Mjtype & msg)
  : msg_(msg)
  {}
  Init_Mjtype_i8 f64(::mj_interfaces::msg::Mjtype::_f64_type arg)
  {
    msg_.f64 = std::move(arg);
    return Init_Mjtype_i8(msg_);
  }

private:
  ::mj_interfaces::msg::Mjtype msg_;
};

class Init_Mjtype_f32
{
public:
  explicit Init_Mjtype_f32(::mj_interfaces::msg::Mjtype & msg)
  : msg_(msg)
  {}
  Init_Mjtype_f64 f32(::mj_interfaces::msg::Mjtype::_f32_type arg)
  {
    msg_.f32 = std::move(arg);
    return Init_Mjtype_f64(msg_);
  }

private:
  ::mj_interfaces::msg::Mjtype msg_;
};

class Init_Mjtype_ch
{
public:
  explicit Init_Mjtype_ch(::mj_interfaces::msg::Mjtype & msg)
  : msg_(msg)
  {}
  Init_Mjtype_f32 ch(::mj_interfaces::msg::Mjtype::_ch_type arg)
  {
    msg_.ch = std::move(arg);
    return Init_Mjtype_f32(msg_);
  }

private:
  ::mj_interfaces::msg::Mjtype msg_;
};

class Init_Mjtype_by
{
public:
  explicit Init_Mjtype_by(::mj_interfaces::msg::Mjtype & msg)
  : msg_(msg)
  {}
  Init_Mjtype_ch by(::mj_interfaces::msg::Mjtype::_by_type arg)
  {
    msg_.by = std::move(arg);
    return Init_Mjtype_ch(msg_);
  }

private:
  ::mj_interfaces::msg::Mjtype msg_;
};

class Init_Mjtype_bo
{
public:
  Init_Mjtype_bo()
  : msg_(::dalidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_Mjtype_by bo(::mj_interfaces::msg::Mjtype::_bo_type arg)
  {
    msg_.bo = std::move(arg);
    return Init_Mjtype_by(msg_);
  }

private:
  ::mj_interfaces::msg::Mjtype msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::mj_interfaces::msg::Mjtype>()
{
  return mj_interfaces::msg::builder::Init_Mjtype_bo();
}

}  // namespace mj_interfaces

#endif  // MJ_INTERFACES__MSG__DETAIL__MJTYPE__BUILDER_HPP_
