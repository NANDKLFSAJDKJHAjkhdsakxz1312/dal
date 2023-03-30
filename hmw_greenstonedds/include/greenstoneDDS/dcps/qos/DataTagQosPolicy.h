/**
*Author: zbf
*Date: 2021/02/06
*Desc: 
*/
#ifndef __GSTONE_DATATAGQOSPOLICY_H
#define __GSTONE_DATATAGQOSPOLICY_H

#include <vector>
#include "dcps_os_type.h"
#include "gs_dds_def.h"

__GS_DDS4CPP_BEGIN_DECLS

namespace gstone
{
    typedef struct GS_DDS4CPP_API Tag
    {
        gstring_t name_;
        gstring_t value_;
    }Tag_t;

    typedef std::vector<Tag> TagSeq;
    typedef TagSeq TagSeq_t;

    typedef struct GS_DDS4CPP_API DataTags
    {
        TagSeq_t tags_;
    }DataTags_t;

    typedef DataTags_t DataTagQosPolicy;

}

__GS_DDS4CPP_END_DECLS

#endif /*__GSTONE_DATATAGQOSPOLICY_H*/
