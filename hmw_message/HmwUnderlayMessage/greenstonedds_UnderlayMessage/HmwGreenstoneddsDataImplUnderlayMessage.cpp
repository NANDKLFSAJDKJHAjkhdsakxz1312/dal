#include <string>

#include "UnderlayMessage.h"
#include "UnderlayMessageTopicDataType.h"
#include "HmwVirtualUnderlayMessage.hpp"

#define DATA_PTR (reinterpret_cast<UnderlayMessage*>(data_ptr_))

class HmwFastddsUnderlayMessage : public HmwVirtualUnderlayMessage
{
public:
    HmwFastddsUnderlayMessage()
    {
        data_ptr_ = new UnderlayMessage();
    }
    ~HmwFastddsUnderlayMessage()
    {
        delete reinterpret_cast<UnderlayMessage*>(data_ptr_);
        data_ptr_ = nullptr;
    }

    void timestamp(int32_t _timestamp) { DATA_PTR->timestamp(_timestamp); }
    int32_t& timestamp() const { return DATA_PTR->timestamp(); }

    void seq(int32_t _seq) { DATA_PTR->seq(_seq); }
    int32_t& seq() { return DATA_PTR->seq(); }

    uint32_t get_data_length() const { return DATA_PTR->data().size(); }
    void set_data_length(uint32_t len) { DATA_PTR->data().resize(len); }
    uint8_t* get_data_ptr() const { return DATA_PTR->data().data(); }

    uint32_t get_datatype_length() const { return DATA_PTR->datatype().size(); }
    void set_datatype_length(uint32_t len) { DATA_PTR->datatype().resize(len); }
    uint8_t* get_datatype_ptr() const { return DATA_PTR->datatype().data(); }

    void seq_num(uint64_t _seq_num) { DATA_PTR->seq_num(_seq_num); }
    uint64_t& seq_num() { return DATA_PTR->seq_num(); }

    uint32_t get_sender_id_length() const { return DATA_PTR->sender_id().size(); }
    void set_sender_id_length(uint32_t len) { DATA_PTR->sender_id().resize(len); }
    uint8_t* get_sender_id_ptr() const { return DATA_PTR->sender_id().data(); }

    uint32_t get_spare_id_length() const { return DATA_PTR->spare_id().size(); }
    void set_spare_id_length(uint32_t len) { DATA_PTR->spare_id().resize(len); }
    uint8_t* get_spare_id_ptr() const { return DATA_PTR->spare_id().data(); }
};

extern "C" HmwFastddsUnderlayMessage* create_msg()
{
    return new HmwFastddsUnderlayMessage();
}

extern "C" void destroy_msg(HmwFastddsUnderlayMessage* p)
{
    delete reinterpret_cast<HmwFastddsUnderlayMessage*>(p);
}

extern "C" void* HmwUnderlayMessageTypeSupport()
{
    return new UnderlayMessageTopicDataType();
}