/**
*Author: zbf
*Date: 2020/12/23
*Desc: 
*/
#ifndef __GSTONE_UTILHELPER_API_H
#define __GSTONE_UTILHELPER_API_H

#include "gs_dds_def.h"

__GS_DDS4CPP_BEGIN_DECLS

namespace gstone
{
    class GS_DDS4CPP_API UtilHelper
    {
        public:
            static int generate_digest(char *_buffer,unsigned int _len,char *_digest,unsigned int _digest_len=16);
    };
}

__GS_DDS4CPP_END_DECLS

#endif /*__GSTONE_UTILHELPER_API_H*/
