/**
*Author: zz
*Date: 2020/12/13
*Desc: 
*/
#ifndef __GSTONE_SUBSCRIBERLISTENER_API_H
#define __GSTONE_SUBSCRIBERLISTENER_API_H

#include "DataReaderListener.h"
#include "../core/ForwardDeclaration.h"
#include "gs_dds_def.h"

__GS_DDS4CPP_BEGIN_DECLS

namespace dds
{
namespace sub
{
    class GS_DDS4CPP_API SubscriberListener : virtual public dds::sub::DataReaderListener
    {
        public:
            SubscriberListener();
            ~SubscriberListener();
        public:
            virtual void on_data_on_readers(dds::sub::Subscriber_ptr subscriber);
    };
}
}

__GS_DDS4CPP_END_DECLS

#endif /*__GSTONE_SUBSCRIBERLISTENER_API_H*/
