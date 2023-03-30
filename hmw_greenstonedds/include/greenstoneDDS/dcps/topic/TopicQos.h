/**
*Author: zz
*Date: 2020/12/13
*Desc: 
*/
#ifndef __GSTONE_TOPICQOS_API_H
#define __GSTONE_TOPICQOS_API_H

//#include "../core/EntityQos.h"
#include "../qos/QosPolicy.h"
#include "gs_dds_def.h"

__GS_DDS4CPP_BEGIN_DECLS

namespace dds
{
namespace topic
{
    class GS_DDS4CPP_API TopicQos
    {
        public:
            TopicQos()=default;
        public:
            EntityFactoryQosPolicy entity_factory;
            TopicDataQosPolicy topic_data;
            DurabilityQosPolicy durability;
            DurabilityServiceQosPolicy durability_service;
            DeadlineQosPolicy deadline;
            LatencyBudgetQosPolicy latency_budget;
            LivelinessQosPolicy liveliness;
            ReliabilityQosPolicy reliability;
            DestinationOrderQosPolicy destination_order;
            HistoryQosPolicy history;
            ResourceLimitsQosPolicy resource_limits;
            TransportPriorityQosPolicy transport_priority;
            LifespanQosPolicy lifespan;
            OwnershipQosPolicy ownership;
    };
}
}

__GS_DDS4CPP_END_DECLS

#endif /*__GSTONE_TOPICQOS_API_H*/
