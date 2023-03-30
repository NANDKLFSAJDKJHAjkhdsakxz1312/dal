/**
*Author: zz
*Date: 2020/12/13
*Desc: 
*/
#ifndef __GSTONE_DOMAINPARTICIPANTQOS_API_H
#define __GSTONE_DOMAINPARTICIPANTQOS_API_H

//#include "../core/EntityQos.h"
#include "../qos/QosPolicy.h"
#include "rtps/ParticipantAttributes.h"
#include  "../qos/PropertyQosPolicy.h"
#include "gs_dds_def.h"

__GS_DDS4CPP_BEGIN_DECLS

namespace dds
{
namespace domain
{
    typedef gstone::PropertyQosPolicy PropertyQosPolicy;
    class GS_DDS4CPP_API DomainParticipantQos
    {
        public:
            UserDataQosPolicy user_data;
            EntityFactoryQosPolicy entity_factory;
		public:
			//todo change to Qos?
			ParticipantAttributes rtps_participant_attributes;
     	public:
            //security's extend,contains within rtps_attributes.
            PropertyQosPolicy property_;
    };
}
}

__GS_DDS4CPP_END_DECLS

#endif /*__GSTONE_DOMAINPARTICIPANTQOS_API_H*/
