/**
*Author: zz
*Date: 2020/12/13
*Desc: 
*/
#ifndef __GSTONE_TENTITY_API_H
#define __GSTONE_TENTITY_API_H

#include "Listener.h"
#include "ForwardDeclaration.h"
#include "gs_dds_def.h"

__GS_DDS4CPP_BEGIN_DECLS

namespace dds
{
namespace core
{
    class GS_DDS4CPP_API Entity
    {
        public:
            //@brief set_listener
            virtual DDS::ReturnCode_t set_listener(dds::core::Listener *listener, DDS::StatusMask mask)=0;
            
            //@brief get_listener
            //This operation allows access the existing Listener attached ot Entity
            //if listener is 'nil',just return it.
            virtual dds::core::Listener *get_listener()=0;

        public:

            //@brief get_statuscondition
            //return statusConditions,which had be attached to waitset.
            virtual dds::core::StatusCondition_ptr get_statuscondition()=0;
            //@brief get_status_changes
            virtual DDS::StatusMask get_status_changes()=0;
            //enable the create entity
            //operation has no effect to the created entity.
            virtual DDS::ReturnCode_t enable()=0;
            //This operation returns the InstanceHandle_t that represents the Entity
            virtual DDS::InstanceHandle_t get_instance_handle()=0;
        protected:
            virtual ~Entity(){}
    };
    typedef Entity* Entity_ptr;
}
}

__GS_DDS4CPP_END_DECLS

#endif /*__GSTONE_TENTITY_API_H*/
