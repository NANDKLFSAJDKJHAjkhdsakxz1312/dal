<<<<<<< HEAD
#ifndef _HMW_UNDERLAY_MESSAGE_HPP_
#define _HMW_UNDERLAY_MESSAGE_HPP_

#include <dlfcn.h>
#include <unistd.h>
#include <atomic>
#include <iostream>
#include "hmw_message/HmwMessage.hpp"
#include "HmwVirtualUnderlayMessage.hpp"

class HmwUnderlayMessage : public HmwMessage
{
public:
    HmwUnderlayMessage();
    ~HmwUnderlayMessage();

    void timestamp(int32_t _timestamp);
    int32_t& timestamp() const;

    void seq(int32_t _seq);
    int32_t& seq();

    void data(const std::vector<uint8_t>& _data);
    void data(std::vector<uint8_t>&& _data);
    const std::vector<uint8_t>& data() const;

    void datatype(const std::vector<uint8_t>& _datatype);
    void datatype(std::vector<uint8_t>&& _datatype);
    const std::vector<uint8_t>& datatype() const;

    void seq_num(uint64_t _seq_num);
    uint64_t& seq_num();

    void sender_id(const std::vector<uint8_t>& _sender_id);
    void sender_id(std::vector<uint8_t>&& _sender_id);
    const std::vector<uint8_t>& sender_id() const;

    void spare_id(const std::vector<uint8_t>& _spare_id);
    void spare_id(std::vector<uint8_t>&& _spare_id);
    const std::vector<uint8_t>& spare_id() const;

public:
    static void Enable();
    static void Disable();
    static void* GetTypeSupport();

private:
    static std::atomic<bool> loaded_flag_;
    static create_func* create_func_;
    static destroy_func* destroy_func_;
    static void* lib_handle_;
};

#endif
=======
#ifndef _HMW_UNDERLAY_MESSAGE_HPP_
#define _HMW_UNDERLAY_MESSAGE_HPP_

#include <dlfcn.h>
#include <unistd.h>
#include <atomic>
#include <iostream>
#include "hmw_message/HmwMessage.hpp"
#include "HmwVirtualUnderlayMessage.hpp"

class HmwUnderlayMessage : public HmwMessage
{
public:
    HmwUnderlayMessage();
    ~HmwUnderlayMessage();

    void timestamp(int32_t _timestamp);
    int32_t& timestamp() const;

    void seq(int32_t _seq);
    int32_t& seq();

    void data(const std::vector<uint8_t>& _data);
    void data(std::vector<uint8_t>&& _data);
    const std::vector<uint8_t>& data() const;

    void datatype(const std::vector<uint8_t>& _datatype);
    void datatype(std::vector<uint8_t>&& _datatype);
    const std::vector<uint8_t>& datatype() const;

    void seq_num(uint64_t _seq_num);
    uint64_t& seq_num();

    void sender_id(const std::vector<uint8_t>& _sender_id);
    void sender_id(std::vector<uint8_t>&& _sender_id);
    const std::vector<uint8_t>& sender_id() const;

    void spare_id(const std::vector<uint8_t>& _spare_id);
    void spare_id(std::vector<uint8_t>&& _spare_id);
    const std::vector<uint8_t>& spare_id() const;

public:
    static void Enable();
    static void Disable();
    static void* GetTypeSupport();

private:
    static std::atomic<bool> loaded_flag_;
    static create_func* create_func_;
    static destroy_func* destroy_func_;
    static void* lib_handle_;
};

#endif
>>>>>>> 832d2261d41fa9b7212648c80c078f5b621bdfe1
