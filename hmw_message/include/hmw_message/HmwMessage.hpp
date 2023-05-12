<<<<<<< HEAD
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
=======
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
>>>>>>> 832d2261d41fa9b7212648c80c078f5b621bdfe1
