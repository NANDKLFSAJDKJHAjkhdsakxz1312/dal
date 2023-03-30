/**
*Author: zbf
*Date: 2020/12/23
*Desc: 
*/
#ifndef __GSTONE_USERDEFINEINTERFACE_API_H
#define __GSTONE_USERDEFINEINTERFACE_API_H

#include <string.h>
#include <typeinfo>
#include <iostream>

#include "CdrState.h"
#include "CdrBuffer.h"
#include "SerializedPayloadHeader.h"
#include "DdsCdr.h"
#include "gs_dds_def.h"

#define HAS_MEMBER(member)\
    template<typename T, typename... Args>struct has_member_##member\
{\
private:\
    template<typename U> static auto Check(int) -> decltype(std::declval<U>().member(std::declval<Args>()...), std::true_type()); \
    template<typename U> static auto Check(...) -> decltype(std::false_type()); \
public:\
static const bool value = std::is_same<decltype(Check<T>(0)), std::true_type>::value; \
}; \

HAS_MEMBER(serialize)
HAS_MEMBER(deserialize)

/*
#define HAS_MEMBER(XXX) \
template<typename T, typename... Args>\
struct has_member_##XXX \
{ \
private:  \
  template<typename U> static auto Check(int) -> decltype(std::declval<U>().XXX(std::declval<Args>()...), std::true_type());  \
  template<typename U> static std::false_type Check(...); \
public: \
  static constexpr auto value = decltype(Check<T>(0))::value; \
};

HAS_MEMBER(serialize)
HAS_MEMBER(deserialize)
*/
__GS_DDS4CPP_BEGIN_DECLS

class DdsCdr;
class GS_DDS4CPP_API UserDefineInterface
{
public:
  virtual ~UserDefineInterface() = default;

	virtual DdsCdr& serialize(DdsCdr& cdr) const = 0;
	virtual DdsCdr& deserialize(DdsCdr& cdr) = 0;
	virtual DdsCdr& deserialize(DdsCdr& cdr, uint32_t data_len) {return cdr;};
};

__GS_DDS4CPP_END_DECLS

#endif /*__GSTONE_USERDEFINEINTERFACE_API_H*/
