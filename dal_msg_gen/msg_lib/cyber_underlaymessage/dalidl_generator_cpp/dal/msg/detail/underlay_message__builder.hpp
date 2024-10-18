// generated from dalidl_generator_cpp/resource/idl__builder.hpp.em
// with input from dal:msg/UnderlayMessage.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "dal/msg/underlay_message.hpp"


#ifndef DAL__MSG__DETAIL__UNDERLAY_MESSAGE__BUILDER_HPP_
#define DAL__MSG__DETAIL__UNDERLAY_MESSAGE__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "dal/msg/detail/underlay_message__struct.hpp"
#include "dal_msg/dalidl_runtime_cpp/message_initialization.hpp"


namespace dal
{

namespace msg
{

namespace builder
{

class Init_UnderlayMessage_spare_id
{
public:
  explicit Init_UnderlayMessage_spare_id(::dal::msg::UnderlayMessage & msg)
  : msg_(msg)
  {}
  ::dal::msg::UnderlayMessage spare_id(::dal::msg::UnderlayMessage::_spare_id_type arg)
  {
    msg_.spare_id = std::move(arg);
    return std::move(msg_);
  }

private:
  ::dal::msg::UnderlayMessage msg_;
};

class Init_UnderlayMessage_sender_id
{
public:
  explicit Init_UnderlayMessage_sender_id(::dal::msg::UnderlayMessage & msg)
  : msg_(msg)
  {}
  Init_UnderlayMessage_spare_id sender_id(::dal::msg::UnderlayMessage::_sender_id_type arg)
  {
    msg_.sender_id = std::move(arg);
    return Init_UnderlayMessage_spare_id(msg_);
  }

private:
  ::dal::msg::UnderlayMessage msg_;
};

class Init_UnderlayMessage_seq_num
{
public:
  explicit Init_UnderlayMessage_seq_num(::dal::msg::UnderlayMessage & msg)
  : msg_(msg)
  {}
  Init_UnderlayMessage_sender_id seq_num(::dal::msg::UnderlayMessage::_seq_num_type arg)
  {
    msg_.seq_num = std::move(arg);
    return Init_UnderlayMessage_sender_id(msg_);
  }

private:
  ::dal::msg::UnderlayMessage msg_;
};

class Init_UnderlayMessage_datatype
{
public:
  explicit Init_UnderlayMessage_datatype(::dal::msg::UnderlayMessage & msg)
  : msg_(msg)
  {}
  Init_UnderlayMessage_seq_num datatype(::dal::msg::UnderlayMessage::_datatype_type arg)
  {
    msg_.datatype = std::move(arg);
    return Init_UnderlayMessage_seq_num(msg_);
  }

private:
  ::dal::msg::UnderlayMessage msg_;
};

class Init_UnderlayMessage_data
{
public:
  explicit Init_UnderlayMessage_data(::dal::msg::UnderlayMessage & msg)
  : msg_(msg)
  {}
  Init_UnderlayMessage_datatype data(::dal::msg::UnderlayMessage::_data_type arg)
  {
    msg_.data = std::move(arg);
    return Init_UnderlayMessage_datatype(msg_);
  }

private:
  ::dal::msg::UnderlayMessage msg_;
};

class Init_UnderlayMessage_seq
{
public:
  explicit Init_UnderlayMessage_seq(::dal::msg::UnderlayMessage & msg)
  : msg_(msg)
  {}
  Init_UnderlayMessage_data seq(::dal::msg::UnderlayMessage::_seq_type arg)
  {
    msg_.seq = std::move(arg);
    return Init_UnderlayMessage_data(msg_);
  }

private:
  ::dal::msg::UnderlayMessage msg_;
};

class Init_UnderlayMessage_timestamp
{
public:
  Init_UnderlayMessage_timestamp()
  : msg_(::dalidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_UnderlayMessage_seq timestamp(::dal::msg::UnderlayMessage::_timestamp_type arg)
  {
    msg_.timestamp = std::move(arg);
    return Init_UnderlayMessage_seq(msg_);
  }

private:
  ::dal::msg::UnderlayMessage msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::dal::msg::UnderlayMessage>()
{
  return dal::msg::builder::Init_UnderlayMessage_timestamp();
}

}  // namespace dal

#endif  // DAL__MSG__DETAIL__UNDERLAY_MESSAGE__BUILDER_HPP_
