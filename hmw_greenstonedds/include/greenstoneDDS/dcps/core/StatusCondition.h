/**
 *Author: zz
 *Date: 2020/12/13
 *Desc:
 */
#ifndef __GSTONE_StatusCondition_API_H
#define __GSTONE_StatusCondition_API_H

#include "Entity.h"
#include "gs_dds_def.h"
#include "Condition.h"

__GS_DDS4CPP_BEGIN_DECLS

namespace gstone
{
    namespace core
    {
        class StatusConditionDelegate;
        class EntityDelegate;
    }
}

namespace dds
{
    namespace core
    {
        class GS_DDS4CPP_API StatusCondition : public dds::core::Condition
        {
        public:
            friend gstone::core::EntityDelegate;

            StatusCondition() = delete;
            StatusCondition(dds::core::Entity_ptr);
            ~StatusCondition();
            DDS::GSTONE_BOOLEAN get_trigger_value();
            DDS::ReturnCode_t set_enabled_statuses(const DDS::StatusMask &mask);
            DDS::StatusMask get_enabled_statuses();
            dds::core::Entity_ptr get_entity();

        private:
            gstone::core::StatusConditionDelegate* pDelegate;
        };
    }
}

__GS_DDS4CPP_END_DECLS

#endif /*__GSTONE_StatusCondition_API_H*/
