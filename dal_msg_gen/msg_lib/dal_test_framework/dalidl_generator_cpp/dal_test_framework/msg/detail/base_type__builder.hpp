// generated from dalidl_generator_cpp/resource/idl__builder.hpp.em
// with input from dal_test_framework:msg/BaseType.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "dal_test_framework/msg/base_type.hpp"


#ifndef DAL_TEST_FRAMEWORK__MSG__DETAIL__BASE_TYPE__BUILDER_HPP_
#define DAL_TEST_FRAMEWORK__MSG__DETAIL__BASE_TYPE__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "dal_test_framework/msg/detail/base_type__struct.hpp"
#include "dal_msg/dalidl_runtime_cpp/message_initialization.hpp"


namespace dal_test_framework
{

namespace msg
{

namespace builder
{

class Init_BaseType_content
{
public:
  explicit Init_BaseType_content(::dal_test_framework::msg::BaseType & msg)
  : msg_(msg)
  {}
  ::dal_test_framework::msg::BaseType content(::dal_test_framework::msg::BaseType::_content_type arg)
  {
    msg_.content = std::move(arg);
    return std::move(msg_);
  }

private:
  ::dal_test_framework::msg::BaseType msg_;
};

class Init_BaseType_timestamp
{
public:
  explicit Init_BaseType_timestamp(::dal_test_framework::msg::BaseType & msg)
  : msg_(msg)
  {}
  Init_BaseType_content timestamp(::dal_test_framework::msg::BaseType::_timestamp_type arg)
  {
    msg_.timestamp = std::move(arg);
    return Init_BaseType_content(msg_);
  }

private:
  ::dal_test_framework::msg::BaseType msg_;
};

class Init_BaseType_writer_name
{
public:
  explicit Init_BaseType_writer_name(::dal_test_framework::msg::BaseType & msg)
  : msg_(msg)
  {}
  Init_BaseType_timestamp writer_name(::dal_test_framework::msg::BaseType::_writer_name_type arg)
  {
    msg_.writer_name = std::move(arg);
    return Init_BaseType_timestamp(msg_);
  }

private:
  ::dal_test_framework::msg::BaseType msg_;
};

class Init_BaseType_writer_guid
{
public:
  explicit Init_BaseType_writer_guid(::dal_test_framework::msg::BaseType & msg)
  : msg_(msg)
  {}
  Init_BaseType_writer_name writer_guid(::dal_test_framework::msg::BaseType::_writer_guid_type arg)
  {
    msg_.writer_guid = std::move(arg);
    return Init_BaseType_writer_name(msg_);
  }

private:
  ::dal_test_framework::msg::BaseType msg_;
};

class Init_BaseType_total
{
public:
  explicit Init_BaseType_total(::dal_test_framework::msg::BaseType & msg)
  : msg_(msg)
  {}
  Init_BaseType_writer_guid total(::dal_test_framework::msg::BaseType::_total_type arg)
  {
    msg_.total = std::move(arg);
    return Init_BaseType_writer_guid(msg_);
  }

private:
  ::dal_test_framework::msg::BaseType msg_;
};

class Init_BaseType_seq
{
public:
  Init_BaseType_seq()
  : msg_(::dalidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_BaseType_total seq(::dal_test_framework::msg::BaseType::_seq_type arg)
  {
    msg_.seq = std::move(arg);
    return Init_BaseType_total(msg_);
  }

private:
  ::dal_test_framework::msg::BaseType msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::dal_test_framework::msg::BaseType>()
{
  return dal_test_framework::msg::builder::Init_BaseType_seq();
}

}  // namespace dal_test_framework

#endif  // DAL_TEST_FRAMEWORK__MSG__DETAIL__BASE_TYPE__BUILDER_HPP_
