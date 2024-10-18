// generated from dalidl_generator_cpp/resource/idl__struct.hpp.em
// with input from mj_interfaces:msg/Mjtype.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "mj_interfaces/msg/mjtype.hpp"


#ifndef MJ_INTERFACES__MSG__DETAIL__MJTYPE__STRUCT_HPP_
#define MJ_INTERFACES__MSG__DETAIL__MJTYPE__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <memory>
#include <string>
#include <vector>

#include "dal_msg/dalidl_runtime_cpp/bounded_vector.hpp"
#include "dal_msg/dalidl_runtime_cpp/message_initialization.hpp"


// Include directives for member types
// Member 'under'
#include "mj_interfaces/msg/detail/mjtypeunder__struct.hpp"

#ifndef _WIN32
# define DEPRECATED__mj_interfaces__msg__Mjtype __attribute__((deprecated))
#else
# define DEPRECATED__mj_interfaces__msg__Mjtype __declspec(deprecated)
#endif

namespace mj_interfaces
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct Mjtype_
{
  using Type = Mjtype_<ContainerAllocator>;

  explicit Mjtype_(dalidl_runtime_cpp::MessageInitialization _init = dalidl_runtime_cpp::MessageInitialization::ALL)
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
      this->up_to_ten_ch_str = "";
      std::fill<typename std::array<int32_t, 5>::iterator, int32_t>(this->five_int_arr.begin(), this->five_int_arr.end(), 0l);
    }
  }

  explicit Mjtype_(const ContainerAllocator & _alloc, dalidl_runtime_cpp::MessageInitialization _init = dalidl_runtime_cpp::MessageInitialization::ALL)
  : str(_alloc),
    up_to_ten_ch_str(_alloc),
    five_int_arr(_alloc),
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
      this->up_to_ten_ch_str = "";
      std::fill<typename std::array<int32_t, 5>::iterator, int32_t>(this->five_int_arr.begin(), this->five_int_arr.end(), 0l);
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
  using _up_to_ten_ch_str_type =
    std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>;
  _up_to_ten_ch_str_type up_to_ten_ch_str;
  using _unbound_int_arr_type =
    std::vector<int32_t, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<int32_t>>;
  _unbound_int_arr_type unbound_int_arr;
  using _five_int_arr_type =
    std::array<int32_t, 5>;
  _five_int_arr_type five_int_arr;
  using _up_to_five_int_arr_type =
    dalidl_runtime_cpp::BoundedVector<int32_t, 5, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<int32_t>>;
  _up_to_five_int_arr_type up_to_five_int_arr;
  using _up_to_five_unbounded_strings_type =
    dalidl_runtime_cpp::BoundedVector<std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>, 5, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>>>;
  _up_to_five_unbounded_strings_type up_to_five_unbounded_strings;
  using _unbounded_array_of_strings_up_to_ten_characters_each_type =
    std::vector<std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>>>;
  _unbounded_array_of_strings_up_to_ten_characters_each_type unbounded_array_of_strings_up_to_ten_characters_each;
  using _up_to_five_strings_up_to_ten_characters_each_type =
    dalidl_runtime_cpp::BoundedVector<std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>, 5, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>>>;
  _up_to_five_strings_up_to_ten_characters_each_type up_to_five_strings_up_to_ten_characters_each;
  using _under_type =
    mj_interfaces::msg::Mjtypeunder_<ContainerAllocator>;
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
  Type & set__up_to_ten_ch_str(
    const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>> & _arg)
  {
    this->up_to_ten_ch_str = _arg;
    return *this;
  }
  Type & set__unbound_int_arr(
    const std::vector<int32_t, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<int32_t>> & _arg)
  {
    this->unbound_int_arr = _arg;
    return *this;
  }
  Type & set__five_int_arr(
    const std::array<int32_t, 5> & _arg)
  {
    this->five_int_arr = _arg;
    return *this;
  }
  Type & set__up_to_five_int_arr(
    const dalidl_runtime_cpp::BoundedVector<int32_t, 5, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<int32_t>> & _arg)
  {
    this->up_to_five_int_arr = _arg;
    return *this;
  }
  Type & set__up_to_five_unbounded_strings(
    const dalidl_runtime_cpp::BoundedVector<std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>, 5, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>>> & _arg)
  {
    this->up_to_five_unbounded_strings = _arg;
    return *this;
  }
  Type & set__unbounded_array_of_strings_up_to_ten_characters_each(
    const std::vector<std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>>> & _arg)
  {
    this->unbounded_array_of_strings_up_to_ten_characters_each = _arg;
    return *this;
  }
  Type & set__up_to_five_strings_up_to_ten_characters_each(
    const dalidl_runtime_cpp::BoundedVector<std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>, 5, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>>> & _arg)
  {
    this->up_to_five_strings_up_to_ten_characters_each = _arg;
    return *this;
  }
  Type & set__under(
    const mj_interfaces::msg::Mjtypeunder_<ContainerAllocator> & _arg)
  {
    this->under = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    mj_interfaces::msg::Mjtype_<ContainerAllocator> *;
  using ConstRawPtr =
    const mj_interfaces::msg::Mjtype_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<mj_interfaces::msg::Mjtype_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<mj_interfaces::msg::Mjtype_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      mj_interfaces::msg::Mjtype_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<mj_interfaces::msg::Mjtype_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      mj_interfaces::msg::Mjtype_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<mj_interfaces::msg::Mjtype_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<mj_interfaces::msg::Mjtype_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<mj_interfaces::msg::Mjtype_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__mj_interfaces__msg__Mjtype
    std::shared_ptr<mj_interfaces::msg::Mjtype_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__mj_interfaces__msg__Mjtype
    std::shared_ptr<mj_interfaces::msg::Mjtype_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const Mjtype_ & other) const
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
    if (this->up_to_ten_ch_str != other.up_to_ten_ch_str) {
      return false;
    }
    if (this->unbound_int_arr != other.unbound_int_arr) {
      return false;
    }
    if (this->five_int_arr != other.five_int_arr) {
      return false;
    }
    if (this->up_to_five_int_arr != other.up_to_five_int_arr) {
      return false;
    }
    if (this->up_to_five_unbounded_strings != other.up_to_five_unbounded_strings) {
      return false;
    }
    if (this->unbounded_array_of_strings_up_to_ten_characters_each != other.unbounded_array_of_strings_up_to_ten_characters_each) {
      return false;
    }
    if (this->up_to_five_strings_up_to_ten_characters_each != other.up_to_five_strings_up_to_ten_characters_each) {
      return false;
    }
    if (this->under != other.under) {
      return false;
    }
    return true;
  }
  bool operator!=(const Mjtype_ & other) const
  {
    return !this->operator==(other);
  }

  static const char* FullyQualifiedName() {
    return "mj_interfaces::msg::Mjtype";
  } 

};  // struct Mjtype_

// alias to use template instance with default allocator
using Mjtype =
  mj_interfaces::msg::Mjtype_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace mj_interfaces

#endif  // MJ_INTERFACES__MSG__DETAIL__MJTYPE__STRUCT_HPP_
