#include <string.h>
#include <string>

#include "HmwVirtualUnderlayMessage.hpp"
#include "UnderlayMessage.h"

#define DATA_PTR (reinterpret_cast<UnderlayMessage*>(data_ptr_))

class HmwCycloneddsUnderlayMessage : public HmwVirtualUnderlayMessage
{
public:
    HmwCycloneddsUnderlayMessage()
    {
        data_ptr_ = UnderlayMessage__alloc();
        memset(data_ptr_, sizeof(UnderlayMessage), 0);
    }
    ~HmwCycloneddsUnderlayMessage()
    {
        DATA_PTR->data._release = false;
        DATA_PTR->data._release = false;
        DATA_PTR->data._release = false;
        DATA_PTR->data._release = false;
        dds_free(DATA_PTR->data._buffer);
        dds_free(DATA_PTR->datatype._buffer);
        dds_free(DATA_PTR->sender_id._buffer);
        dds_free(DATA_PTR->spare_id._buffer);
        UnderlayMessage_free(data_ptr_, DDS_FREE_ALL);
        data_ptr_ = nullptr;
    }

    void timestamp(int32_t _timestamp) { DATA_PTR->timestamp = _timestamp; }
    int32_t& timestamp() const { return DATA_PTR->timestamp; }

    void seq(int32_t _seq) { DATA_PTR->seq = _seq; }
    int32_t& seq() { return DATA_PTR->seq; }

    uint32_t get_data_length() const { return DATA_PTR->data._length; }
    uint8_t* get_data_ptr() const { return DATA_PTR->data._buffer; }
    void set_data_length(uint32_t len)
    {
        if (len > DATA_PTR->data._length) {
            DATA_PTR->data._buffer = (uint8_t*)dds_realloc((void*)DATA_PTR->data._buffer, len);
        }
        DATA_PTR->data._length = len;
    }

    uint32_t get_datatype_length() const { return DATA_PTR->datatype._length; }
    uint8_t* get_datatype_ptr() const { return DATA_PTR->datatype._buffer; }
    void set_datatype_length(uint32_t len)
    {
        if (len > DATA_PTR->datatype._length) {
            DATA_PTR->datatype._buffer = (uint8_t*)dds_realloc((void*)DATA_PTR->datatype._buffer, len);
        }
        DATA_PTR->datatype._length = len;
    }

    void seq_num(uint64_t _seq_num) { DATA_PTR->seq_num = _seq_num; }
    uint64_t& seq_num() { return DATA_PTR->seq_num; }

    uint32_t get_sender_id_length() const { return DATA_PTR->sender_id._length; }
    uint8_t* get_sender_id_ptr() const { return DATA_PTR->sender_id._buffer; }
    void set_sender_id_length(uint32_t len)
    {
        if (len > DATA_PTR->sender_id._length) {
            DATA_PTR->sender_id._buffer = (uint8_t*)dds_realloc((void*)DATA_PTR->sender_id._buffer, len);
        }
        DATA_PTR->sender_id._length = len;
    }

    uint32_t get_spare_id_length() const { return DATA_PTR->spare_id._length; }
    uint8_t* get_spare_id_ptr() const { return DATA_PTR->spare_id._buffer; }
    void set_spare_id_length(uint32_t len)
    {
        if (len > DATA_PTR->spare_id._length) {
            DATA_PTR->spare_id._buffer = (uint8_t*)dds_realloc((void*)DATA_PTR->spare_id._buffer, len);
        }
        DATA_PTR->spare_id._length = len;
    }
};

extern "C" HmwCycloneddsUnderlayMessage* create_msg()
{
    return new HmwCycloneddsUnderlayMessage();
}

extern "C" void destroy_msg(HmwCycloneddsUnderlayMessage* p)
{
    delete reinterpret_cast<HmwCycloneddsUnderlayMessage*>(p);
}

extern "C" void* HmwUnderlayMessageTypeSupport()
{
    return const_cast<dds_topic_descriptor_t*>(&UnderlayMessage_desc);
}