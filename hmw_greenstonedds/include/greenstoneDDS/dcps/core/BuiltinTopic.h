/**
*Author: zz
*Date: 2020/12/13
*Desc: 
*/
#ifndef __GSTONE_BUILTIN_TOPIC_API_H
#define __GSTONE_BUILTIN_TOPIC_API_H

#include <stdio.h>
#include <string>

#include "gs_dds_def.h"

__GS_DDS4CPP_BEGIN_DECLS

namespace DDS
{
    class GS_DDS4CPP_API QosPolicy{
        public:
            std::string name;
    };  
}

__GS_DDS4CPP_END_DECLS

#endif /*__GSTONE_BUILTIN_TOPIC_API_H*/
