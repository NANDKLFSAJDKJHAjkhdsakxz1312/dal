/**
*Author: zz
*Date: 2020/12/13
*Desc: 
*/
#ifndef __GSTONE_LISTENER_API_H
#define __GSTONE_LISTENER_API_H

#include "dds_base_type.h"
#include "gs_dds_def.h"

__GS_DDS4CPP_BEGIN_DECLS

namespace dds
{
namespace core
{
    class GS_DDS4CPP_API Listener
    {
        protected:
             virtual ~Listener(){};
    };
}
}

__GS_DDS4CPP_END_DECLS

#endif /*__GSTONE_LISTENER_API_H*/
