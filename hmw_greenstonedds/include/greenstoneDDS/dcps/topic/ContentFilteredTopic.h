/**
*Author: zz
*Date: 2020/12/13
*Desc: 
*/
#ifndef __GSTONE_CONTENTFILTEREDTOPIC_API_H
#define __GSTONE_CONTENTFILTEREDTOPIC_API_H

#include "TopicDescription.h"
#include "Topic.h"
#include "../core/CoreTypes.h"
#include "gs_dds_def.h"

__GS_DDS4CPP_BEGIN_DECLS

namespace dds
{
namespace topic
{
    class ContentFilteredTopic;
    typedef ContentFilteredTopic* ContentFilteredTopic_ptr;
    class GS_DDS4CPP_API ContentFilteredTopic
        :public dds::topic::TopicDescription
    {
        public:
            typedef dds::core::StringSeq StringSeq;
        public:
            virtual dds::topic::Topic_ptr get_related_topic()=0;
            virtual DDS::ReturnCode_t get_expression_parameters(StringSeq &_expression)=0;
            virtual DDS::ReturnCode_t set_expression_parameters(StringSeq &_expression)=0;
        protected:
            virtual ~ContentFilteredTopic(){}
    };
}
}

__GS_DDS4CPP_END_DECLS

#endif /*__GSTONE_CONTENTFILTEREDTOPIC_API_H*/
