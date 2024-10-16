// generated from dalidl_generator_cpp/resource/idl__builder.hpp.em
// with input from my_package:msg/AllType.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "my_package/msg/all_type.hpp"


#ifndef MY_PACKAGE__MSG__DETAIL__ALL_TYPE__BUILDER_HPP_
#define MY_PACKAGE__MSG__DETAIL__ALL_TYPE__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "my_package/msg/detail/all_type__struct.hpp"
#include "dal_msg/dalidl_runtime_cpp/message_initialization.hpp"


namespace my_package
{

namespace msg
{

namespace builder
{

class Init_AllType_under
{
public:
  explicit Init_AllType_under(::my_package::msg::AllType & msg)
  : msg_(msg)
  {}
  ::my_package::msg::AllType under(::my_package::msg::AllType::_under_type arg)
  {
    msg_.under = std::move(arg);
    return std::move(msg_);
  }

private:
  ::my_package::msg::AllType msg_;
};

class Init_AllType_unbound_u8_arr
{
public:
  explicit Init_AllType_unbound_u8_arr(::my_package::msg::AllType & msg)
  : msg_(msg)
  {}
  Init_AllType_under unbound_u8_arr(::my_package::msg::AllType::_unbound_u8_arr_type arg)
  {
    msg_.unbound_u8_arr = std::move(arg);
    return Init_AllType_under(msg_);
  }

private:
  ::my_package::msg::AllType msg_;
};

class Init_AllType_u8_arr
{
public:
  explicit Init_AllType_u8_arr(::my_package::msg::AllType & msg)
  : msg_(msg)
  {}
  Init_AllType_unbound_u8_arr u8_arr(::my_package::msg::AllType::_u8_arr_type arg)
  {
    msg_.u8_arr = std::move(arg);
    return Init_AllType_unbound_u8_arr(msg_);
  }

private:
  ::my_package::msg::AllType msg_;
};

class Init_AllType_str
{
public:
  explicit Init_AllType_str(::my_package::msg::AllType & msg)
  : msg_(msg)
  {}
  Init_AllType_u8_arr str(::my_package::msg::AllType::_str_type arg)
  {
    msg_.str = std::move(arg);
    return Init_AllType_u8_arr(msg_);
  }

private:
  ::my_package::msg::AllType msg_;
};

class Init_AllType_u64
{
public:
  explicit Init_AllType_u64(::my_package::msg::AllType & msg)
  : msg_(msg)
  {}
  Init_AllType_str u64(::my_package::msg::AllType::_u64_type arg)
  {
    msg_.u64 = std::move(arg);
    return Init_AllType_str(msg_);
  }

private:
  ::my_package::msg::AllType msg_;
};

class Init_AllType_u32
{
public:
  explicit Init_AllType_u32(::my_package::msg::AllType & msg)
  : msg_(msg)
  {}
  Init_AllType_u64 u32(::my_package::msg::AllType::_u32_type arg)
  {
    msg_.u32 = std::move(arg);
    return Init_AllType_u64(msg_);
  }

private:
  ::my_package::msg::AllType msg_;
};

class Init_AllType_u16
{
public:
  explicit Init_AllType_u16(::my_package::msg::AllType & msg)
  : msg_(msg)
  {}
  Init_AllType_u32 u16(::my_package::msg::AllType::_u16_type arg)
  {
    msg_.u16 = std::move(arg);
    return Init_AllType_u32(msg_);
  }

private:
  ::my_package::msg::AllType msg_;
};

class Init_AllType_u8
{
public:
  explicit Init_AllType_u8(::my_package::msg::AllType & msg)
  : msg_(msg)
  {}
  Init_AllType_u16 u8(::my_package::msg::AllType::_u8_type arg)
  {
    msg_.u8 = std::move(arg);
    return Init_AllType_u16(msg_);
  }

private:
  ::my_package::msg::AllType msg_;
};

class Init_AllType_i64
{
public:
  explicit Init_AllType_i64(::my_package::msg::AllType & msg)
  : msg_(msg)
  {}
  Init_AllType_u8 i64(::my_package::msg::AllType::_i64_type arg)
  {
    msg_.i64 = std::move(arg);
    return Init_AllType_u8(msg_);
  }

private:
  ::my_package::msg::AllType msg_;
};

class Init_AllType_i32
{
public:
  explicit Init_AllType_i32(::my_package::msg::AllType & msg)
  : msg_(msg)
  {}
  Init_AllType_i64 i32(::my_package::msg::AllType::_i32_type arg)
  {
    msg_.i32 = std::move(arg);
    return Init_AllType_i64(msg_);
  }

private:
  ::my_package::msg::AllType msg_;
};

class Init_AllType_i16
{
public:
  explicit Init_AllType_i16(::my_package::msg::AllType & msg)
  : msg_(msg)
  {}
  Init_AllType_i32 i16(::my_package::msg::AllType::_i16_type arg)
  {
    msg_.i16 = std::move(arg);
    return Init_AllType_i32(msg_);
  }

private:
  ::my_package::msg::AllType msg_;
};

class Init_AllType_i8
{
public:
  explicit Init_AllType_i8(::my_package::msg::AllType & msg)
  : msg_(msg)
  {}
  Init_AllType_i16 i8(::my_package::msg::AllType::_i8_type arg)
  {
    msg_.i8 = std::move(arg);
    return Init_AllType_i16(msg_);
  }

private:
  ::my_package::msg::AllType msg_;
};

class Init_AllType_f64
{
public:
  explicit Init_AllType_f64(::my_package::msg::AllType & msg)
  : msg_(msg)
  {}
  Init_AllType_i8 f64(::my_package::msg::AllType::_f64_type arg)
  {
    msg_.f64 = std::move(arg);
    return Init_AllType_i8(msg_);
  }

private:
  ::my_package::msg::AllType msg_;
};

class Init_AllType_f32
{
public:
  explicit Init_AllType_f32(::my_package::msg::AllType & msg)
  : msg_(msg)
  {}
  Init_AllType_f64 f32(::my_package::msg::AllType::_f32_type arg)
  {
    msg_.f32 = std::move(arg);
    return Init_AllType_f64(msg_);
  }

private:
  ::my_package::msg::AllType msg_;
};

class Init_AllType_ch
{
public:
  explicit Init_AllType_ch(::my_package::msg::AllType & msg)
  : msg_(msg)
  {}
  Init_AllType_f32 ch(::my_package::msg::AllType::_ch_type arg)
  {
    msg_.ch = std::move(arg);
    return Init_AllType_f32(msg_);
  }

private:
  ::my_package::msg::AllType msg_;
};

class Init_AllType_by
{
public:
  explicit Init_AllType_by(::my_package::msg::AllType & msg)
  : msg_(msg)
  {}
  Init_AllType_ch by(::my_package::msg::AllType::_by_type arg)
  {
    msg_.by = std::move(arg);
    return Init_AllType_ch(msg_);
  }

private:
  ::my_package::msg::AllType msg_;
};

class Init_AllType_bo
{
public:
  Init_AllType_bo()
  : msg_(::dalidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_AllType_by bo(::my_package::msg::AllType::_bo_type arg)
  {
    msg_.bo = std::move(arg);
    return Init_AllType_by(msg_);
  }

private:
  ::my_package::msg::AllType msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::my_package::msg::AllType>()
{
  return my_package::msg::builder::Init_AllType_bo();
}

}  // namespace my_package

#endif  // MY_PACKAGE__MSG__DETAIL__ALL_TYPE__BUILDER_HPP_
