#include <string.h>
#include <string>

#include "HmwVirtualUnderlayMessage.hpp"
#include "UnderlayMessage.h"
#include "UnderlayMessageSupport.h"
#include "UnderlayMessagePlugin.h"

#define DATA_PTR (reinterpret_cast<UnderlayMessage*>(data_ptr_))

class HmwRticonnextddsUnderlayMessage : public HmwVirtualUnderlayMessage
{
public:
    HmwRticonnextddsUnderlayMessage()
    {
        data_ptr_ = UnderlayMessageTypeSupport::create_data();
    }
    ~HmwRticonnextddsUnderlayMessage()
    {
        UnderlayMessageTypeSupport::delete_data(DATA_PTR);
        data_ptr_ = nullptr;
    }

    void timestamp(int32_t _timestamp) { DATA_PTR->timestamp = _timestamp; }
    int32_t& timestamp() const { return DATA_PTR->timestamp; }

    void seq(int32_t _seq) { DATA_PTR->seq = _seq; }
    int32_t& seq() { return DATA_PTR->seq; }

    uint32_t get_data_length() const { return DATA_PTR->data._length; }
    uint8_t* get_data_ptr() const { return DATA_PTR->data.get_contiguous_buffer(); }
    void set_data_length(uint32_t len)
    {
        if (len > DATA_PTR->data._length) {
            DATA_PTR->data.from_array(DATA_PTR->data.get_contiguous_buffer(), len);
        }
        DATA_PTR->data._length = len;
    }

    uint32_t get_datatype_length() const { return DATA_PTR->datatype._length; }
    uint8_t* get_datatype_ptr() const { return DATA_PTR->datatype.get_contiguous_buffer(); }
    void set_datatype_length(uint32_t len)
    {
        if (len > DATA_PTR->datatype._length) {
            DATA_PTR->datatype.from_array(DATA_PTR->datatype.get_contiguous_buffer(), len);
        }
        DATA_PTR->datatype._length = len;
    }

    void seq_num(uint64_t _seq_num) { DATA_PTR->seq_num = _seq_num; }
    uint64_t& seq_num() { return (uint64_t &)(DATA_PTR->seq_num); }

    uint32_t get_sender_id_length() const { return DATA_PTR->sender_id._length; }
    uint8_t* get_sender_id_ptr() const { return DATA_PTR->sender_id.get_contiguous_buffer(); }
    void set_sender_id_length(uint32_t len)
    {
        if (len > DATA_PTR->sender_id._length) {
            DATA_PTR->sender_id.from_array(DATA_PTR->sender_id.get_contiguous_buffer(), len);
        }
        DATA_PTR->sender_id._length = len;
    }

    uint32_t get_spare_id_length() const { return DATA_PTR->spare_id._length; }
    uint8_t* get_spare_id_ptr() const { return DATA_PTR->spare_id.get_contiguous_buffer(); }
    void set_spare_id_length(uint32_t len)
    {
        if (len > DATA_PTR->spare_id._length) {
            DATA_PTR->spare_id.from_array(DATA_PTR->spare_id.get_contiguous_buffer(), len);
        }
        DATA_PTR->spare_id._length = len;
    }
};

extern "C" HmwRticonnextddsUnderlayMessage* create_msg()
{
    return new HmwRticonnextddsUnderlayMessage();
}

extern "C" void destroy_msg(HmwRticonnextddsUnderlayMessage* p)
{
    delete reinterpret_cast<HmwRticonnextddsUnderlayMessage*>(p);
}

extern "C" void* HmwUnderlayMessageTypeSupport()
{
    Rti_TypeSupport_S *rti_type_support_ = new Rti_TypeSupport_S;
    *rti_type_support_ = {UnderlayMessageTypeSupport::get_type_name, 
        (rti_register_type*)UnderlayMessageTypeSupport::register_type,
        (rti_unregister_type*)UnderlayMessageTypeSupport::unregister_type};
    return rti_type_support_;
}