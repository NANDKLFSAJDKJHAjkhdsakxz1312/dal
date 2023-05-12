<<<<<<< HEAD
#ifndef _HMW_VIRTUAL_UNDERLAY_MESSAGE_HPP_
#define _HMW_VIRTUAL_UNDERLAY_MESSAGE_HPP_

#include <string>
#include <vector>
#include "hmw_message/HmwVirtualMessage.hpp"

class HmwVirtualUnderlayMessage : public HmwVirtualMessage
{
public:
    HmwVirtualUnderlayMessage() {}
    virtual ~HmwVirtualUnderlayMessage() {}

    virtual void timestamp(int32_t _timestamp) = 0;
    virtual int32_t& timestamp() const = 0;

    virtual void seq(int32_t _seq) = 0;
    virtual int32_t& seq() = 0;

    virtual void data(const std::vector<uint8_t>& _data) = 0;
    virtual void data(std::vector<uint8_t>&& _data) = 0;
    virtual const std::vector<uint8_t>& data() const = 0;

    virtual void datatype(const std::vector<uint8_t>& _datatype) = 0;
    virtual void datatype(std::vector<uint8_t>&& _datatype) = 0;
    virtual const std::vector<uint8_t>& datatype() const = 0;

    virtual void seq_num(uint64_t _seq_num) = 0;
    virtual uint64_t& seq_num() = 0;

    virtual void sender_id(const std::vector<uint8_t>& _sender_id) = 0;
    virtual void sender_id(std::vector<uint8_t>&& _sender_id) = 0;
    virtual const std::vector<uint8_t>& sender_id() const = 0;

    virtual void spare_id(const std::vector<uint8_t>& _spare_id) = 0;
    virtual void spare_id(std::vector<uint8_t>&& _spare_id) = 0;
    virtual const std::vector<uint8_t>& spare_id() const = 0;
};

typedef HmwVirtualUnderlayMessage*(create_func)();
typedef void(destroy_func)(HmwVirtualUnderlayMessage*);
typedef void*(get_type_support)();

#endif
=======
#ifndef _HMW_VIRTUAL_UNDERLAY_MESSAGE_HPP_
#define _HMW_VIRTUAL_UNDERLAY_MESSAGE_HPP_

#include <string>
#include <vector>
#include "hmw_message/HmwVirtualMessage.hpp"

class HmwVirtualUnderlayMessage : public HmwVirtualMessage
{
public:
    HmwVirtualUnderlayMessage() {}
    virtual ~HmwVirtualUnderlayMessage() {}

    virtual void timestamp(int32_t _timestamp) = 0;
    virtual int32_t& timestamp() const = 0;

    virtual void seq(int32_t _seq) = 0;
    virtual int32_t& seq() = 0;

    virtual void data(const std::vector<uint8_t>& _data) = 0;
    virtual void data(std::vector<uint8_t>&& _data) = 0;
    virtual const std::vector<uint8_t>& data() const = 0;

    virtual void datatype(const std::vector<uint8_t>& _datatype) = 0;
    virtual void datatype(std::vector<uint8_t>&& _datatype) = 0;
    virtual const std::vector<uint8_t>& datatype() const = 0;

    virtual void seq_num(uint64_t _seq_num) = 0;
    virtual uint64_t& seq_num() = 0;

    virtual void sender_id(const std::vector<uint8_t>& _sender_id) = 0;
    virtual void sender_id(std::vector<uint8_t>&& _sender_id) = 0;
    virtual const std::vector<uint8_t>& sender_id() const = 0;

    virtual void spare_id(const std::vector<uint8_t>& _spare_id) = 0;
    virtual void spare_id(std::vector<uint8_t>&& _spare_id) = 0;
    virtual const std::vector<uint8_t>& spare_id() const = 0;
};

typedef HmwVirtualUnderlayMessage*(create_func)();
typedef void(destroy_func)(HmwVirtualUnderlayMessage*);
typedef void*(get_type_support)();

#endif
>>>>>>> 832d2261d41fa9b7212648c80c078f5b621bdfe1
