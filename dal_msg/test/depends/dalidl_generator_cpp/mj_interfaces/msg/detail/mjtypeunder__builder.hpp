// generated from dalidl_generator_cpp/resource/idl__builder.hpp.em
// with input from mj_interfaces:msg/Mjtypeunder.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "mj_interfaces/msg/mjtypeunder.hpp"


#ifndef MJ_INTERFACES__MSG__DETAIL__MJTYPEUNDER__BUILDER_HPP_
#define MJ_INTERFACES__MSG__DETAIL__MJTYPEUNDER__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "mj_interfaces/msg/detail/mjtypeunder__struct.hpp"
#include "dal_msg/dalidl_runtime_cpp/message_initialization.hpp"


namespace mj_interfaces
{

namespace msg
{

namespace builder
{

class Init_Mjtypeunder_un_int_arr
{
public:
  explicit Init_Mjtypeunder_un_int_arr(::mj_interfaces::msg::Mjtypeunder & msg)
  : msg_(msg)
  {}
  ::mj_interfaces::msg::Mjtypeunder un_int_arr(::mj_interfaces::msg::Mjtypeunder::_un_int_arr_type arg)
  {
    msg_.un_int_arr = std::move(arg);
    return std::move(msg_);
  }

private:
  ::mj_interfaces::msg::Mjtypeunder msg_;
};

class Init_Mjtypeunder_name
{
public:
  Init_Mjtypeunder_name()
  : msg_(::dalidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_Mjtypeunder_un_int_arr name(::mj_interfaces::msg::Mjtypeunder::_name_type arg)
  {
    msg_.name = std::move(arg);
    return Init_Mjtypeunder_un_int_arr(msg_);
  }

private:
  ::mj_interfaces::msg::Mjtypeunder msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::mj_interfaces::msg::Mjtypeunder>()
{
  return mj_interfaces::msg::builder::Init_Mjtypeunder_name();
}

}  // namespace mj_interfaces

#endif  // MJ_INTERFACES__MSG__DETAIL__MJTYPEUNDER__BUILDER_HPP_
