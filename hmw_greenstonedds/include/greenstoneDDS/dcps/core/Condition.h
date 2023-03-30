/**
 *Author: zz
 *Date: 2020/12/13
 *Desc:
 */
#ifndef __GSTONE_CONDITION_API_H
#define __GSTONE_CONDITION_API_H

#include "dds_base_type.h"
#include "gs_dds_def.h"

__GS_DDS4CPP_BEGIN_DECLS

namespace gstone
{
    namespace core
    {
        class ConditionDelegate;
        class WaitSetDelegate;
    }
}

namespace dds
{
    namespace core
    {
        class GS_DDS4CPP_API Condition
        {
        public:
            friend gstone::core::WaitSetDelegate;

            virtual DDS::GSTONE_BOOLEAN get_trigger_value() = 0;
            virtual ~Condition() {}

        protected:
            std::shared_ptr<gstone::core::ConditionDelegate> mDelegate;
        };
        typedef Condition *Condition_ptr;
    }
}

__GS_DDS4CPP_END_DECLS

#endif /*__GSTONE_CONDITION_API_H*/
