/**
*Author: zz
*Date: 2020/12/13
*Desc: 
*/
#ifndef __GSTONE_PUBLISHERLISTENER_API_H
#define __GSTONE_PUBLISHERLISTENER_API_H

#include "DataWriterListener.h"
#include "gs_dds_def.h"

__GS_DDS4CPP_BEGIN_DECLS

namespace dds
{
namespace pub
{
    class GS_DDS4CPP_API PublisherListener : public virtual dds::pub::DataWriterListener
    {
        public:
            virtual ~PublisherListener(){};
            
    };
}
}

__GS_DDS4CPP_END_DECLS

#endif /*__GSTONE_PUBLISHERLISTENER_API_H*/
