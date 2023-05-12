<<<<<<< HEAD
#include <string>

#include "UnderlayMessage.h"
#include "UnderlayMessageTopicDataType.h"
#include "HmwVirtualUnderlayMessage.hpp"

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

    void timestamp(int32_t _timestamp)
    {
        (reinterpret_cast<UnderlayMessage*>(data_ptr_))->timestamp(_timestamp);
    }
    int32_t& timestamp() const
    {
        return (reinterpret_cast<UnderlayMessage*>(data_ptr_))->timestamp();
    }

    void seq(int32_t _seq)
    {
        (reinterpret_cast<UnderlayMessage*>(data_ptr_))->seq(_seq);
    }
    int32_t& seq()
    {
        return (reinterpret_cast<UnderlayMessage*>(data_ptr_))->seq();
    }

    void data(const std::vector<uint8_t> &_data)
    {
        (reinterpret_cast<UnderlayMessage*>(data_ptr_))->data(_data);
    }
    void data(std::vector<uint8_t> &&_data)
    {
        (reinterpret_cast<UnderlayMessage*>(data_ptr_))->data(_data);
    }
    const std::vector<uint8_t>& data() const
    {
        return (reinterpret_cast<UnderlayMessage*>(data_ptr_))->data();
    }

    void datatype(const std::vector<uint8_t> &_data)
    {
        (reinterpret_cast<UnderlayMessage*>(data_ptr_))->datatype(_data);
    }
    void datatype(std::vector<uint8_t> &&_data)
    {
        (reinterpret_cast<UnderlayMessage*>(data_ptr_))->datatype(_data);
    }
    const std::vector<uint8_t>& datatype() const
    {
        return (reinterpret_cast<UnderlayMessage*>(data_ptr_))->datatype();
    }

    void seq_num(uint64_t _seq_num)
    {
        (reinterpret_cast<UnderlayMessage*>(data_ptr_))->seq_num(_seq_num);
    }
    uint64_t& seq_num()
    {
        return (reinterpret_cast<UnderlayMessage*>(data_ptr_))->seq_num();
    }

    void sender_id(const std::vector<uint8_t> &_data)
    {
        (reinterpret_cast<UnderlayMessage*>(data_ptr_))->sender_id(_data);
    }
    void sender_id(std::vector<uint8_t> &&_data)
    {
        (reinterpret_cast<UnderlayMessage*>(data_ptr_))->sender_id(_data);
    }
    const std::vector<uint8_t>& sender_id() const
    {
        return (reinterpret_cast<UnderlayMessage*>(data_ptr_))->sender_id();
    }

    void spare_id(const std::vector<uint8_t> &_data)
    {
        (reinterpret_cast<UnderlayMessage*>(data_ptr_))->spare_id(_data);
    }
    void spare_id(std::vector<uint8_t> &&_data)
    {
        (reinterpret_cast<UnderlayMessage*>(data_ptr_))->spare_id(_data);
    }
    const std::vector<uint8_t>& spare_id() const
    {
        return (reinterpret_cast<UnderlayMessage*>(data_ptr_))->spare_id();
    }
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
=======
#include <string>

#include "UnderlayMessage.h"
#include "UnderlayMessageTopicDataType.h"
#include "HmwVirtualUnderlayMessage.hpp"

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

    void timestamp(int32_t _timestamp)
    {
        (reinterpret_cast<UnderlayMessage*>(data_ptr_))->timestamp(_timestamp);
    }
    int32_t& timestamp() const
    {
        return (reinterpret_cast<UnderlayMessage*>(data_ptr_))->timestamp();
    }

    void seq(int32_t _seq)
    {
        (reinterpret_cast<UnderlayMessage*>(data_ptr_))->seq(_seq);
    }
    int32_t& seq()
    {
        return (reinterpret_cast<UnderlayMessage*>(data_ptr_))->seq();
    }

    void data(const std::vector<uint8_t> &_data)
    {
        (reinterpret_cast<UnderlayMessage*>(data_ptr_))->data(_data);
    }
    void data(std::vector<uint8_t> &&_data)
    {
        (reinterpret_cast<UnderlayMessage*>(data_ptr_))->data(_data);
    }
    const std::vector<uint8_t>& data() const
    {
        return (reinterpret_cast<UnderlayMessage*>(data_ptr_))->data();
    }

    void datatype(const std::vector<uint8_t> &_data)
    {
        (reinterpret_cast<UnderlayMessage*>(data_ptr_))->datatype(_data);
    }
    void datatype(std::vector<uint8_t> &&_data)
    {
        (reinterpret_cast<UnderlayMessage*>(data_ptr_))->datatype(_data);
    }
    const std::vector<uint8_t>& datatype() const
    {
        return (reinterpret_cast<UnderlayMessage*>(data_ptr_))->datatype();
    }

    void seq_num(uint64_t _seq_num)
    {
        (reinterpret_cast<UnderlayMessage*>(data_ptr_))->seq_num(_seq_num);
    }
    uint64_t& seq_num()
    {
        return (reinterpret_cast<UnderlayMessage*>(data_ptr_))->seq_num();
    }

    void sender_id(const std::vector<uint8_t> &_data)
    {
        (reinterpret_cast<UnderlayMessage*>(data_ptr_))->sender_id(_data);
    }
    void sender_id(std::vector<uint8_t> &&_data)
    {
        (reinterpret_cast<UnderlayMessage*>(data_ptr_))->sender_id(_data);
    }
    const std::vector<uint8_t>& sender_id() const
    {
        return (reinterpret_cast<UnderlayMessage*>(data_ptr_))->sender_id();
    }

    void spare_id(const std::vector<uint8_t> &_data)
    {
        (reinterpret_cast<UnderlayMessage*>(data_ptr_))->spare_id(_data);
    }
    void spare_id(std::vector<uint8_t> &&_data)
    {
        (reinterpret_cast<UnderlayMessage*>(data_ptr_))->spare_id(_data);
    }
    const std::vector<uint8_t>& spare_id() const
    {
        return (reinterpret_cast<UnderlayMessage*>(data_ptr_))->spare_id();
    }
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
>>>>>>> 832d2261d41fa9b7212648c80c078f5b621bdfe1
}