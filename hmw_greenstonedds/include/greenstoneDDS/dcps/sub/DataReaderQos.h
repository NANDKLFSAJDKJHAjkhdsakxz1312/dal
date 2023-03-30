/**
*Author: zz
*Date: 2020/12/13
*Desc: 
*/
#ifndef __GSTONE_DATAREADERQOS_API_H
#define __GSTONE_DATAREADERQOS_API_H

//#include "../core/EntityQos.h"
#include "../qos/QosPolicy.h"
#include "rtps/Locator.h"
#include "../qos/PropertyQosPolicy.h"
#include "gs_dds_def.h"

__GS_DDS4CPP_BEGIN_DECLS

namespace dds
{
namespace sub
{
	class GS_DDS4CPP_API DataReaderAttributes
	{
	public:
		Duration_t heartbeatResponseDelay;
		Duration_t heartbeatSuppressionDuration;

		int commKind;
		bool isAutoOp;
		bool sendRedundantAck;
		UINT32_T RedundantAckPeriod;
		UINT32_T ackWitchDataPerSeqNum;

		DataReaderAttributes()
		{
			heartbeatResponseDelay.setMillisecond(100);
			heartbeatSuppressionDuration.setMillisecond(1);
			commKind = LOCATOR_KIND_UDPv4;
			isAutoOp = true;
			sendRedundantAck = false;
			RedundantAckPeriod = 200;
			ackWitchDataPerSeqNum = 0;
		}
	};

    class GS_DDS4CPP_API DataReaderQos
    {
        public:
			DataReaderQos()
			{
				reliability.kind = RELIABLE_RELIABILITY_QOS;
				resource_limits.max_instances = 0;
				resource_limits.max_samples = 0;
				resource_limits.max_samples_per_instance = 0;
			}
        public:
			EntityFactoryQosPolicy entity_factory;
            DurabilityQosPolicy durability;
            DeadlineQosPolicy deadline;
            LatencyBudgetQosPolicy latency_budget;
            LivelinessQosPolicy liveliness;
            ReliabilityQosPolicy reliability;
            DestinationOrderQosPolicy destination_order;
            HistoryQosPolicy history;
            ResourceLimitsQosPolicy resource_limits;
            UserDataQosPolicy user_data;
            OwnershipQosPolicy ownership;
            TimeBasedFilterQosPolicy time_based_filter;
            ReaderDataLifecycleQosPolicy reader_data_lifecycle;
        public:
			DataReaderAttributes attributes;
        
        public:
            //security
            gstone::PropertyQosPolicy property_;
            //rtps::DataTagQosPolicy data_tags;
    };
}
}

__GS_DDS4CPP_END_DECLS

#endif /*__GSTONE_DATAREADERQOS_API_H*/
