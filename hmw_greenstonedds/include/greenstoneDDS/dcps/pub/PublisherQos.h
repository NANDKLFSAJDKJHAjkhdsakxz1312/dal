/**
*Author: zz
*Date: 2020/12/13
*Desc: 
*/
#ifndef __GSTONE_PUBLISHERQOS_API_H
#define __GSTONE_PUBLISHERQOS_API_H

//#include "../core/EntityQos.h"
#include "../qos/QosPolicy.h"
#include "gs_dds_def.h"

__GS_DDS4CPP_BEGIN_DECLS

namespace dds
{
namespace pub
{
    class GS_DDS4CPP_API PublisherQos
    {
        public:
            PublisherQos()=default;
			~PublisherQos() = default;
        public:
            PresentationQosPolicy presentation;
            PartitionQosPolicy partition;
            GroupDataQosPolicy group_data;
            EntityFactoryQosPolicy entity_factory;
    };
}
}

__GS_DDS4CPP_END_DECLS

#endif /*__GSTONE_PUBLISHERQOS_API_H*/
