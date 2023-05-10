#ifndef _HMW_MESSAGE_HPP_
#define _HMW_MESSAGE_HPP_

#include "HmwVirtualMessage.hpp"

class HmwMessage
{
public:
    HmwMessage() {}
    virtual ~HmwMessage() {}

    HmwVirtualMessage* data_impl_ = nullptr;
};

#endif
