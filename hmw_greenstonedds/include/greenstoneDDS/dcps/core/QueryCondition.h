/**
 *Author: zz
 *Date: 2020/12/13
 *Desc:
 */
#ifndef __GSTONE_QUERYCONDITION_API_H
#define __GSTONE_QUERYCONDITION_API_H

#include <vector>
#include "gs_dds_def.h"
#include "Condition.h"
#include "core/CoreTypes.h"
#include "core/ForwardDeclaration.h"

__GS_DDS4CPP_BEGIN_DECLS

namespace gstone
{
    namespace core
    {
        class QueryConditionDelegate;
    }
}

namespace dds
{
    namespace core
    {
        class GS_DDS4CPP_API QueryCondition : public dds::core::Condition
        {
        public:
            QueryCondition() = delete;
            QueryCondition(dds::sub::DataReader_ptr reader,
                           DDS::SampleStateMask sampleMask,
                           DDS::ViewStateMask viewMask,
                           DDS::InstanceStateMask instanceMask,
                           std::string queryExpression,
                           dds::core::StringSeq queryParameters);
            ~QueryCondition();

            DDS::GSTONE_BOOLEAN get_trigger_value();
            dds::sub::DataReader_ptr get_datareader();
            DDS::SampleStateMask get_sample_state_mask();
            DDS::ViewStateMask get_view_state_mask();
            DDS::InstanceStateMask get_instance_state_mask();
            std::string get_query_expression();
            DDS::ReturnCode_t get_query_parameters(dds::core::StringSeq &query_parameters);
            DDS::ReturnCode_t set_query_parameters(dds::core::StringSeq &query_parameters);

        private:
            gstone::core::QueryConditionDelegate *pDelegate;
        };
        typedef QueryCondition *QueryCondition_ptr;
    }
}

__GS_DDS4CPP_END_DECLS

#endif /*__GSTONE_QUERYCONDITION_API_H*/
