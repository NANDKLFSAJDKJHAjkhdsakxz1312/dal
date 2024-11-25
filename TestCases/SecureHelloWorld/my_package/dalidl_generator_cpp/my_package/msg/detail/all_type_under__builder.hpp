// generated from dalidl_generator_cpp/resource/idl__builder.hpp.em
// with input from my_package:msg/AllTypeUnder.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "my_package/msg/all_type_under.hpp"


#ifndef MY_PACKAGE__MSG__DETAIL__ALL_TYPE_UNDER__BUILDER_HPP_
#define MY_PACKAGE__MSG__DETAIL__ALL_TYPE_UNDER__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "my_package/msg/detail/all_type_under__struct.hpp"
#include "dal_msg/dalidl_runtime_cpp/message_initialization.hpp"


namespace my_package
{

namespace msg
{

namespace builder
{

class Init_AllTypeUnder_un_int_arr
{
public:
  explicit Init_AllTypeUnder_un_int_arr(::my_package::msg::AllTypeUnder & msg)
  : msg_(msg)
  {}
  ::my_package::msg::AllTypeUnder un_int_arr(::my_package::msg::AllTypeUnder::_un_int_arr_type arg)
  {
    msg_.un_int_arr = std::move(arg);
    return std::move(msg_);
  }

private:
  ::my_package::msg::AllTypeUnder msg_;
};

class Init_AllTypeUnder_name
{
public:
  Init_AllTypeUnder_name()
  : msg_(::dalidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_AllTypeUnder_un_int_arr name(::my_package::msg::AllTypeUnder::_name_type arg)
  {
    msg_.name = std::move(arg);
    return Init_AllTypeUnder_un_int_arr(msg_);
  }

private:
  ::my_package::msg::AllTypeUnder msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::my_package::msg::AllTypeUnder>()
{
  return my_package::msg::builder::Init_AllTypeUnder_name();
}

}  // namespace my_package

#endif  // MY_PACKAGE__MSG__DETAIL__ALL_TYPE_UNDER__BUILDER_HPP_
