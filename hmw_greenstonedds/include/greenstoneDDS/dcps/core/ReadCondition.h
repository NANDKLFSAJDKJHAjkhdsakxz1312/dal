/**
 *Author: zz
 *Date: 2020/12/13
 *Desc:
 */
#ifndef __GSTONE_READCONDITION_API_H
#define __GSTONE_READCONDITION_API_H

#include "core/Condition.h"
#include "gs_dds_def.h"
#include "ForwardDeclaration.h"

__GS_DDS4CPP_BEGIN_DECLS

namespace gstone
{
    namespace core
    {
        class ReadConditionDelegate;
    }
}

namespace dds
{
    namespace core
    {
        class GS_DDS4CPP_API ReadCondition : public dds::core::Condition
        {
        public:
            ReadCondition() = delete;
            ReadCondition(dds::sub::DataReader_ptr, DDS::SampleStateMask, DDS::ViewStateMask, DDS::InstanceStateMask);
            virtual ~ReadCondition();

            virtual DDS::GSTONE_BOOLEAN get_trigger_value();
            virtual dds::sub::DataReader_ptr get_datareader();
            virtual DDS::SampleStateMask get_sample_state_mask();
            virtual DDS::ViewStateMask get_view_state_mask();
            virtual DDS::InstanceStateMask get_instance_state_mask();

        private:
            gstone::core::ReadConditionDelegate *pDelegate;
        };
        typedef ReadCondition *ReadCondition_ptr;
    }
}

__GS_DDS4CPP_END_DECLS

#endif /*__GSTONE_READCONDITION_API_H*/
