// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from my_package:msg/FixedType.idl
// generated code does not contain a copyright notice

#ifndef MY_PACKAGE__MSG__DETAIL__FIXED_TYPE__BUILDER_HPP_
#define MY_PACKAGE__MSG__DETAIL__FIXED_TYPE__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "my_package/msg/detail/fixed_type__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace my_package
{

namespace msg
{

namespace builder
{

class Init_FixedType_by
{
public:
  explicit Init_FixedType_by(::my_package::msg::FixedType & msg)
  : msg_(msg)
  {}
  ::my_package::msg::FixedType by(::my_package::msg::FixedType::_by_type arg)
  {
    msg_.by = std::move(arg);
    return std::move(msg_);
  }

private:
  ::my_package::msg::FixedType msg_;
};

class Init_FixedType_bo
{
public:
  Init_FixedType_bo()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_FixedType_by bo(::my_package::msg::FixedType::_bo_type arg)
  {
    msg_.bo = std::move(arg);
    return Init_FixedType_by(msg_);
  }

private:
  ::my_package::msg::FixedType msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::my_package::msg::FixedType>()
{
  return my_package::msg::builder::Init_FixedType_bo();
}

}  // namespace my_package

#endif  // MY_PACKAGE__MSG__DETAIL__FIXED_TYPE__BUILDER_HPP_
