#ifndef __GSTONE_GUARD_CONDITION_API_H
#define __GSTONE_GUARD_CONDITION_API_H

#include "gs_dds_def.h"
#include "Condition.h"

__GS_DDS4CPP_BEGIN_DECLS

namespace gstone
{
    namespace core
    {
        class GuardConditionDelegate;
        class WaitSetDelegate;
    }
}

namespace dds
{
    namespace core
    {
        class GS_DDS4CPP_API GuardCondition : public dds::core::Condition
        {
        public:
            friend gstone::core::WaitSetDelegate;

            GuardCondition();
            ~GuardCondition();
            DDS::GSTONE_BOOLEAN get_trigger_value();
            DDS::ReturnCode_t set_trigger_value(DDS::GSTONE_BOOLEAN value);

        private:
            // std::shared_ptr<gstone::core::GuardConditionDelegate> mDelegate;
            gstone::core::GuardConditionDelegate *pDelegate;
        };
    }
}

__GS_DDS4CPP_END_DECLS

#endif /*__GSTONE_GUARDCONDITION_API_H*/
