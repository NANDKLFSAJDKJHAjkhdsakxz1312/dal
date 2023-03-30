/**
*Author: zz
*Date: 2020/12/13
*Desc: 
*/
#ifndef __GSTONE_CORETYPES_API_H
#define __GSTONE_CORETYPES_API_H

#include <vector>
#include <set>
#include <string>

#include "dds_base_type.h"
#include "gs_dds_def.h"

__GS_DDS4CPP_BEGIN_DECLS

namespace dds
{
    namespace core
    {
        typedef std::vector<DDS::GSTONE_UCHAR> BytesSeq;
        typedef std::vector<std::string> StringSeq;
        //typedef std::vector<dds::core::QosPolicy> qosPolicySeq;
        typedef std::set<DDS::InstanceHandle_t> HandleSeq;
        typedef std::vector<DDS::SampleInfo> SampleInfoSeq;
        //typedef std::nullptr_t null_type;
        class GS_DDS4CPP_API null_type {};
        //typedef std::true_type 	true_type;
 
        //typedef std::false_type false_type;
        const null_type null = {};
        //const dds::core::null_type dds::core::null = {};

    }
}

__GS_DDS4CPP_END_DECLS

#endif /*__GSTONE_CORETYPES_API_H*/
