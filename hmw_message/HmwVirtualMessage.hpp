
#ifndef _HMW_VIRTUAL_MESSAGE_HPP_
#define _HMW_VIRTUAL_MESSAGE_HPP_

class HmwVirtualMessage
{
public:
    HmwVirtualMessage() {}
    virtual ~HmwVirtualMessage() {}

    void* data_ptr_ = nullptr;
};

#endif