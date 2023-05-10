#ifndef _HMW_MESSAGE_HPP_
#define _HMW_MESSAGE_HPP_

#include "hmw_message/HmwVirtualMessage.hpp"

class HmwMessage
{
public:
    HmwMessage() {}
    virtual ~HmwMessage() {}

    HmwVirtualMessage* data_impl_ = nullptr;
};

#endif
