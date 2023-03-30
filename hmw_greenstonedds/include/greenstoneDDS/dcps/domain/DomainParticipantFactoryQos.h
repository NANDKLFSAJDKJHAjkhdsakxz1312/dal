/**
*Author: zz
*Date: 2020/12/13
*Desc: 
*/
#ifndef __GSTONE_DOMAINPARTICIPANTFACTORYQOS_API_H
#define __GSTONE_DOMAINPARTICIPANTFACTORYQOS_API_H

#include "../qos/QosPolicy.h"
#include "gs_dds_def.h"

__GS_DDS4CPP_BEGIN_DECLS

namespace dds
{
namespace domain
{
    class GS_DDS4CPP_API DomainParticipantFactoryQos
    {
        public:
            DomainParticipantFactoryQos()=default;
        public:
            EntityFactoryQosPolicy entity_factory;
    };
}
}

__GS_DDS4CPP_END_DECLS

#endif /*__GSTONE_DOMAINPARTICIPANTFACTORYQOS_API_H*/
