/**
 *Author: zz
 *Date: 2020/12/13
 *Desc:
 */
#ifndef __GSTONE_WAITSET_API_H
#define __GSTONE_WAITSET_API_H

#include <vector>
#include "dds_base_type.h"
#include "Condition.h"
#include "gs_dds_def.h"

__GS_DDS4CPP_BEGIN_DECLS

namespace gstone
{
    namespace core
    {
        class WaitSetDelegate;
    }
}

namespace dds
{
    namespace core
    {
        typedef std::vector<dds::core::Condition_ptr> ConditionSeq;
        class GS_DDS4CPP_API WaitSet
        {
        public:
            WaitSet();
            ~WaitSet();
            DDS::ReturnCode_t detach_condition(dds::core::Condition_ptr a_condition);
            DDS::ReturnCode_t attach_condition(dds::core::Condition_ptr a_condition);
            DDS::ReturnCode_t wait(ConditionSeq &active_conditions, const Duration_t &timeout);
            DDS::ReturnCode_t get_conditions(ConditionSeq &attached_conditions);

        private:
            std::shared_ptr<gstone::core::WaitSetDelegate> mDelegate;
        };
    }
}

__GS_DDS4CPP_END_DECLS

#endif /*__GSTONE_WAITSET_API_H*/
