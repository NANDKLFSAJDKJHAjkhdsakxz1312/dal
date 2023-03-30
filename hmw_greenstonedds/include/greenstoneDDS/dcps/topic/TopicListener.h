/**
*Author: zz
*Date: 2020/12/13
*Desc: 
*/
#ifndef __GSTONE_TOPICLISTENER_API_H
#define __GSTONE_TOPICLISTENER_API_H

#include "../core/Listener.h"
#include "../core/Status.h"
#include "../core/ForwardDeclaration.h"
#include "gs_dds_def.h"

__GS_DDS4CPP_BEGIN_DECLS

namespace dds
{
namespace topic
{
    class Topic;
    class GS_DDS4CPP_API TopicListener: virtual public dds::core::Listener
    {
        public:
            typedef dds::topic::Topic *Topic_out;
        public:
            TopicListener();
            ~TopicListener();
        public:
            virtual void on_inconsistent_topic(Topic_out topic,dds::core::status::InconsistentTopicStatus &status);
    };
}
}

__GS_DDS4CPP_END_DECLS

#endif /*__GSTONE_TOPICLISTENER_API_H*/