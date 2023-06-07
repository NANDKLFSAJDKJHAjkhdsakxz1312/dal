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
    int32_t& seq() const;

    uint32_t get_data_length() const;
    void set_data_length(uint32_t len);
    uint8_t* get_data_ptr() const;

    uint32_t get_datatype_length() const;
    void set_datatype_length(uint32_t len);
    uint8_t* get_datatype_ptr() const;

    void seq_num(uint64_t _seq_num);
    uint64_t& seq_num() const;

    uint32_t get_sender_id_length() const;
    void set_sender_id_length(uint32_t len);
    uint8_t* get_sender_id_ptr() const;

    uint32_t get_spare_id_length() const;
    void set_spare_id_length(uint32_t len);
    uint8_t* get_spare_id_ptr() const;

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
