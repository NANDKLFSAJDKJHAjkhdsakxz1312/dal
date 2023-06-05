#include <string.h>
#include <string>

#include "HmwVirtualUnderlayMessage.hpp"
#include "UnderlayMessage.h"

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
        UnderlayMessage_free(data_ptr_, DDS_FREE_ALL);
        data_ptr_ = nullptr;
    }

    void timestamp(int32_t _timestamp)
    {
        (reinterpret_cast<UnderlayMessage*>(data_ptr_))->timestamp = _timestamp;
    }
    int32_t& timestamp() const
    {
        return (reinterpret_cast<UnderlayMessage*>(data_ptr_))->timestamp;
    }

    void seq(int32_t _seq)
    {
        (reinterpret_cast<UnderlayMessage*>(data_ptr_))->seq = _seq;
    }
    int32_t& seq()
    {
        return (reinterpret_cast<UnderlayMessage*>(data_ptr_))->seq;
    }

    void data(const std::vector<uint8_t>& _data)
    {
        data_ = std::move(_data);
        (reinterpret_cast<UnderlayMessage*>(data_ptr_))->data._maximum = data_.size();
        (reinterpret_cast<UnderlayMessage*>(data_ptr_))->data._length = data_.size();
        (reinterpret_cast<UnderlayMessage*>(data_ptr_))->data._buffer =
            const_cast<uint8_t*>(data_.data());
        (reinterpret_cast<UnderlayMessage*>(data_ptr_))->data._release = 0;
    }
    void data(std::vector<uint8_t>&& _data)
    {
        data_ = std::move(_data);
        (reinterpret_cast<UnderlayMessage*>(data_ptr_))->data._maximum = data_.size();
        (reinterpret_cast<UnderlayMessage*>(data_ptr_))->data._length = data_.size();
        (reinterpret_cast<UnderlayMessage*>(data_ptr_))->data._buffer = data_.data();
        (reinterpret_cast<UnderlayMessage*>(data_ptr_))->data._release = 0;
    }
    const std::vector<uint8_t>& data() const
    {
        uint32_t len = (reinterpret_cast<UnderlayMessage*>(data_ptr_))->data._length;
        uint8_t* buf = (reinterpret_cast<UnderlayMessage*>(data_ptr_))->data._buffer;

        if (data_.capacity() < len) {
            data_.resize(len);
        }
        data_.assign(buf, buf + len);
        return data_;
    }

    void datatype(const std::vector<uint8_t>& _datatype)
    {
        datatype_ = std::move(_datatype);
        (reinterpret_cast<UnderlayMessage*>(data_ptr_))->datatype._maximum = datatype_.size();
        (reinterpret_cast<UnderlayMessage*>(data_ptr_))->datatype._length = datatype_.size();
        (reinterpret_cast<UnderlayMessage*>(data_ptr_))->datatype._buffer =
            const_cast<uint8_t*>(datatype_.data());
        (reinterpret_cast<UnderlayMessage*>(data_ptr_))->datatype._release = 0;
    }
    void datatype(std::vector<uint8_t>&& _datatype)
    {
        datatype_ = std::move(_datatype);
        (reinterpret_cast<UnderlayMessage*>(data_ptr_))->datatype._maximum = datatype_.size();
        (reinterpret_cast<UnderlayMessage*>(data_ptr_))->datatype._length = datatype_.size();
        (reinterpret_cast<UnderlayMessage*>(data_ptr_))->datatype._buffer = datatype_.data();
        (reinterpret_cast<UnderlayMessage*>(data_ptr_))->datatype._release = 0;
    }
    const std::vector<uint8_t>& datatype() const
    {
        uint32_t len = (reinterpret_cast<UnderlayMessage*>(data_ptr_))->datatype._length;
        uint8_t* buf = (reinterpret_cast<UnderlayMessage*>(data_ptr_))->datatype._buffer;

        if (datatype_.capacity() < len) {
            datatype_.resize(len);
        }
        datatype_.assign(buf, buf + len);
        return datatype_;
    }

    void seq_num(uint64_t _seq_num)
    {
        (reinterpret_cast<UnderlayMessage*>(data_ptr_))->seq_num = _seq_num;
    }
    uint64_t& seq_num()
    {
        return (reinterpret_cast<UnderlayMessage*>(data_ptr_))->seq_num;
    }

    void sender_id(const std::vector<uint8_t>& _sender_id)
    {
        sender_id_ = std::move(_sender_id);
        (reinterpret_cast<UnderlayMessage*>(data_ptr_))->sender_id._maximum = sender_id_.size();
        (reinterpret_cast<UnderlayMessage*>(data_ptr_))->sender_id._length = sender_id_.size();
        (reinterpret_cast<UnderlayMessage*>(data_ptr_))->sender_id._buffer =
            const_cast<uint8_t*>(sender_id_.data());
        (reinterpret_cast<UnderlayMessage*>(data_ptr_))->sender_id._release = 0;
    }
    void sender_id(std::vector<uint8_t>&& _sender_id)
    {
        sender_id_ = std::move(_sender_id);
        (reinterpret_cast<UnderlayMessage*>(data_ptr_))->sender_id._maximum = sender_id_.size();
        (reinterpret_cast<UnderlayMessage*>(data_ptr_))->sender_id._length = sender_id_.size();
        (reinterpret_cast<UnderlayMessage*>(data_ptr_))->sender_id._buffer = sender_id_.data();
        (reinterpret_cast<UnderlayMessage*>(data_ptr_))->sender_id._release = 0;
    }
    const std::vector<uint8_t>& sender_id() const
    {
        uint32_t len = (reinterpret_cast<UnderlayMessage*>(data_ptr_))->sender_id._length;
        uint8_t* buf = (reinterpret_cast<UnderlayMessage*>(data_ptr_))->sender_id._buffer;

        if (sender_id_.capacity() < len) {
            sender_id_.resize(len);
        }
        sender_id_.assign(buf, buf + len);
        return sender_id_;
    }

    void spare_id(const std::vector<uint8_t>& _spare_id)
    {
        spare_id_ = std::move(_spare_id);
        (reinterpret_cast<UnderlayMessage*>(data_ptr_))->spare_id._maximum = spare_id_.size();
        (reinterpret_cast<UnderlayMessage*>(data_ptr_))->spare_id._length = spare_id_.size();
        (reinterpret_cast<UnderlayMessage*>(data_ptr_))->spare_id._buffer =
            const_cast<uint8_t*>(spare_id_.data());
        (reinterpret_cast<UnderlayMessage*>(data_ptr_))->spare_id._release = 0;
    }
    void spare_id(std::vector<uint8_t>&& _spare_id)
    {
        spare_id_ = std::move(_spare_id);
        (reinterpret_cast<UnderlayMessage*>(data_ptr_))->spare_id._maximum = spare_id_.size();
        (reinterpret_cast<UnderlayMessage*>(data_ptr_))->spare_id._length = spare_id_.size();
        (reinterpret_cast<UnderlayMessage*>(data_ptr_))->spare_id._buffer = spare_id_.data();
        (reinterpret_cast<UnderlayMessage*>(data_ptr_))->spare_id._release = 0;
    }
    const std::vector<uint8_t>& spare_id() const
    {
        uint32_t len = (reinterpret_cast<UnderlayMessage*>(data_ptr_))->spare_id._length;
        uint8_t* buf = (reinterpret_cast<UnderlayMessage*>(data_ptr_))->spare_id._buffer;

        if (spare_id_.capacity() < len) {
            spare_id_.resize(len);
        }
        spare_id_.assign(buf, buf + len);
        return spare_id_;
    }

private:
    mutable std::vector<uint8_t> data_;
    mutable std::vector<uint8_t> datatype_;
    mutable std::vector<uint8_t> sender_id_;
    mutable std::vector<uint8_t> spare_id_;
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