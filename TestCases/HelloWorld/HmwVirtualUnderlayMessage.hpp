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

    virtual uint32_t get_data_length() const = 0;
    virtual void set_data_length(uint32_t len) = 0;
    virtual uint8_t* get_data_ptr() const = 0;

    virtual uint32_t get_datatype_length() const = 0;
    virtual void set_datatype_length(uint32_t len) = 0;
    virtual uint8_t* get_datatype_ptr() const = 0;

    virtual void seq_num(uint64_t _seq_num) = 0;
    virtual uint64_t& seq_num() = 0;

    virtual uint32_t get_sender_id_length() const = 0;
    virtual void set_sender_id_length(uint32_t len) = 0;
    virtual uint8_t* get_sender_id_ptr() const = 0;

    virtual uint32_t get_spare_id_length() const = 0;
    virtual void set_spare_id_length(uint32_t len) = 0;
    virtual uint8_t* get_spare_id_ptr() const = 0;
};

typedef HmwVirtualUnderlayMessage*(create_func)();
typedef void(destroy_func)(HmwVirtualUnderlayMessage*);
typedef void*(get_type_support)();

#endif
