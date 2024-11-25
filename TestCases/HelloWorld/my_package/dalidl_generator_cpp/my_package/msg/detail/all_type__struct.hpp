// generated from dalidl_generator_cpp/resource/idl__struct.hpp.em
// with input from my_package:msg/AllType.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "my_package/msg/all_type.hpp"


#ifndef MY_PACKAGE__MSG__DETAIL__ALL_TYPE__STRUCT_HPP_
#define MY_PACKAGE__MSG__DETAIL__ALL_TYPE__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <memory>
#include <string>
#include <vector>

#include "dal_msg/dalidl_runtime_cpp/bounded_vector.hpp"
#include "dal_msg/dalidl_runtime_cpp/message_initialization.hpp"


// Include directives for member types
// Member 'under'
#include "my_package/msg/detail/all_type_under__struct.hpp"

#ifndef _WIN32
# define DEPRECATED__my_package__msg__AllType __attribute__((deprecated))
#else
# define DEPRECATED__my_package__msg__AllType __declspec(deprecated)
#endif

namespace my_package
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct AllType_
{
  using Type = AllType_<ContainerAllocator>;

  explicit AllType_(dalidl_runtime_cpp::MessageInitialization _init = dalidl_runtime_cpp::MessageInitialization::ALL)
  : under(_init)
  {
    if (dalidl_runtime_cpp::MessageInitialization::ALL == _init ||
      dalidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->bo = false;
      this->by = 0;
      this->ch = 0;
      this->f32 = 0.0f;
      this->f64 = 0.0;
      this->i8 = 0;
      this->i16 = 0;
      this->i32 = 0l;
      this->i64 = 0ll;
      this->u8 = 0;
      this->u16 = 0;
      this->u32 = 0ul;
      this->u64 = 0ull;
      this->str = "";
      std::fill<typename std::array<uint8_t, 5>::iterator, uint8_t>(this->u8_arr.begin(), this->u8_arr.end(), 0);
    }
  }

  explicit AllType_(const ContainerAllocator & _alloc, dalidl_runtime_cpp::MessageInitialization _init = dalidl_runtime_cpp::MessageInitialization::ALL)
  : str(_alloc),
    u8_arr(_alloc),
    under(_alloc, _init)
  {
    if (dalidl_runtime_cpp::MessageInitialization::ALL == _init ||
      dalidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->bo = false;
      this->by = 0;
      this->ch = 0;
      this->f32 = 0.0f;
      this->f64 = 0.0;
      this->i8 = 0;
      this->i16 = 0;
      this->i32 = 0l;
      this->i64 = 0ll;
      this->u8 = 0;
      this->u16 = 0;
      this->u32 = 0ul;
      this->u64 = 0ull;
      this->str = "";
      std::fill<typename std::array<uint8_t, 5>::iterator, uint8_t>(this->u8_arr.begin(), this->u8_arr.end(), 0);
    }
  }

  // field types and members
  using _bo_type =
    bool;
  _bo_type bo;
  using _by_type =
    unsigned char;
  _by_type by;
  using _ch_type =
    uint8_t;
  _ch_type ch;
  using _f32_type =
    float;
  _f32_type f32;
  using _f64_type =
    double;
  _f64_type f64;
  using _i8_type =
    int8_t;
  _i8_type i8;
  using _i16_type =
    int16_t;
  _i16_type i16;
  using _i32_type =
    int32_t;
  _i32_type i32;
  using _i64_type =
    int64_t;
  _i64_type i64;
  using _u8_type =
    uint8_t;
  _u8_type u8;
  using _u16_type =
    uint16_t;
  _u16_type u16;
  using _u32_type =
    uint32_t;
  _u32_type u32;
  using _u64_type =
    uint64_t;
  _u64_type u64;
  using _str_type =
    std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>;
  _str_type str;
  using _u8_arr_type =
    std::array<uint8_t, 5>;
  _u8_arr_type u8_arr;
  using _unbound_u8_arr_type =
    std::vector<uint8_t, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<uint8_t>>;
  _unbound_u8_arr_type unbound_u8_arr;
  using _under_type =
    my_package::msg::AllTypeUnder_<ContainerAllocator>;
  _under_type under;

  // setters for named parameter idiom
  Type & set__bo(
    const bool & _arg)
  {
    this->bo = _arg;
    return *this;
  }
  Type & set__by(
    const unsigned char & _arg)
  {
    this->by = _arg;
    return *this;
  }
  Type & set__ch(
    const uint8_t & _arg)
  {
    this->ch = _arg;
    return *this;
  }
  Type & set__f32(
    const float & _arg)
  {
    this->f32 = _arg;
    return *this;
  }
  Type & set__f64(
    const double & _arg)
  {
    this->f64 = _arg;
    return *this;
  }
  Type & set__i8(
    const int8_t & _arg)
  {
    this->i8 = _arg;
    return *this;
  }
  Type & set__i16(
    const int16_t & _arg)
  {
    this->i16 = _arg;
    return *this;
  }
  Type & set__i32(
    const int32_t & _arg)
  {
    this->i32 = _arg;
    return *this;
  }
  Type & set__i64(
    const int64_t & _arg)
  {
    this->i64 = _arg;
    return *this;
  }
  Type & set__u8(
    const uint8_t & _arg)
  {
    this->u8 = _arg;
    return *this;
  }
  Type & set__u16(
    const uint16_t & _arg)
  {
    this->u16 = _arg;
    return *this;
  }
  Type & set__u32(
    const uint32_t & _arg)
  {
    this->u32 = _arg;
    return *this;
  }
  Type & set__u64(
    const uint64_t & _arg)
  {
    this->u64 = _arg;
    return *this;
  }
  Type & set__str(
    const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>> & _arg)
  {
    this->str = _arg;
    return *this;
  }
  Type & set__u8_arr(
    const std::array<uint8_t, 5> & _arg)
  {
    this->u8_arr = _arg;
    return *this;
  }
  Type & set__unbound_u8_arr(
    const std::vector<uint8_t, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<uint8_t>> & _arg)
  {
    this->unbound_u8_arr = _arg;
    return *this;
  }
  Type & set__under(
    const my_package::msg::AllTypeUnder_<ContainerAllocator> & _arg)
  {
    this->under = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    my_package::msg::AllType_<ContainerAllocator> *;
  using ConstRawPtr =
    const my_package::msg::AllType_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<my_package::msg::AllType_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<my_package::msg::AllType_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      my_package::msg::AllType_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<my_package::msg::AllType_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      my_package::msg::AllType_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<my_package::msg::AllType_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<my_package::msg::AllType_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<my_package::msg::AllType_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__my_package__msg__AllType
    std::shared_ptr<my_package::msg::AllType_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__my_package__msg__AllType
    std::shared_ptr<my_package::msg::AllType_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const AllType_ & other) const
  {
    if (this->bo != other.bo) {
      return false;
    }
    if (this->by != other.by) {
      return false;
    }
    if (this->ch != other.ch) {
      return false;
    }
    if (this->f32 != other.f32) {
      return false;
    }
    if (this->f64 != other.f64) {
      return false;
    }
    if (this->i8 != other.i8) {
      return false;
    }
    if (this->i16 != other.i16) {
      return false;
    }
    if (this->i32 != other.i32) {
      return false;
    }
    if (this->i64 != other.i64) {
      return false;
    }
    if (this->u8 != other.u8) {
      return false;
    }
    if (this->u16 != other.u16) {
      return false;
    }
    if (this->u32 != other.u32) {
      return false;
    }
    if (this->u64 != other.u64) {
      return false;
    }
    if (this->str != other.str) {
      return false;
    }
    if (this->u8_arr != other.u8_arr) {
      return false;
    }
    if (this->unbound_u8_arr != other.unbound_u8_arr) {
      return false;
    }
    if (this->under != other.under) {
      return false;
    }
    return true;
  }
  bool operator!=(const AllType_ & other) const
  {
    return !this->operator==(other);
  }

  static const char* FullyQualifiedName() {
    return "my_package::msg::AllType";
  } 

};  // struct AllType_

// alias to use template instance with default allocator
using AllType =
  my_package::msg::AllType_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace my_package

#endif  // MY_PACKAGE__MSG__DETAIL__ALL_TYPE__STRUCT_HPP_
