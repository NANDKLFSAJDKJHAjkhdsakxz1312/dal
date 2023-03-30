/**
*Author: zz
*Date: 2020/12/13
*Desc: 
*/
#ifndef __GSTONE_MULTITOPIC_API_H
#define __GSTONE_MULTITOPIC_API_H

#include "Topic.h"
#include "TopicDescription.h"
#include "../core/CoreTypes.h"
#include "gs_dds_def.h"

__GS_DDS4CPP_BEGIN_DECLS

namespace dds
{
namespace topic
{
    class MultiTopic;
    typedef MultiTopic* MultiTopic_ptr;
    class GS_DDS4CPP_API MultiTopic: public dds::topic::TopicDescription
    {
        public:
            typedef dds::core::StringSeq StringSeq;
        public:
            virtual DDS::ReturnCode_t get_expression_parameters(StringSeq &_expression)=0;
            virtual DDS::ReturnCode_t set_expression_parameters(StringSeq &_expression)=0; 
        protected:
            std::string mSubscriptions;
            virtual ~MultiTopic(){}
    };
}
}

__GS_DDS4CPP_END_DECLS

#endif /*__GSTONE_MULTITOPIC_API_H*/
