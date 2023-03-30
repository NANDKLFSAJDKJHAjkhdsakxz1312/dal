/**
*Author: zz
*Date: 2020/12/13
*Desc: 
*/
#ifndef __GSTONE_DATAWRITERQOS_API_H
#define __GSTONE_DATAWRITERQOS_API_H

//#include "../core/EntityQos.h"
#include "../qos/QosPolicy.h"
#include "PITypes.h"
//#include "greenstone-RTPS/src/structure/PropertyPolicy.h"
#include "../qos/PropertyQosPolicy.h"
#include "rtps/Locator.h"
#include "gs_dds_def.h"

__GS_DDS4CPP_BEGIN_DECLS

namespace dds
{
namespace pub
{
#define MAX_UDP_DATA_SIZE 65507
	class GS_DDS4CPP_API DataWriterAttributes
	{
	public:
		GS_BOOL isStateful;
		GS_BOOL isWithKey;
		GS_BOOL pushMode;
		GS_BOOL isSync;
		//! Liveliness kind
		//LivelinessQosPolicyKind liveliness_kind_;
		//! Liveliness lease duration
		//Duration_t liveliness_lease_duration;

		//default udp4
		INT32_T commKind;
		//default true
		GS_BOOL isAutoOp;
		UINT32_T batchSize;
		UINT32_T maxFragSize;
		UINT32_T heartbeatPeriod;  //ms
		UINT32_T nackResponseDelay;//ms
		UINT32_T nackSupperRessionDuration;//ms
		UINT32_T historyCacheCapacity;
		UINT32_T dataChannelFlowCtlBandWidth;
		UINT32_T flowCtlThreshold;
		UINT32_T hbWithDataPerSeqNum;
		UINT32_T readerActiveDuration;  //ms
		UINT32_T maxShmFragSize;
		GS_BOOL enableZeroCopy;
		UINT32_T zeroCopyMemorySize;
		GS_BOOL enableTs = false;
		GS_BOOL enableGroupSend;

	public:
		DataWriterAttributes()
		{
			isStateful = true;
			isWithKey = false;
			pushMode = true;
			isSync = false;
			commKind = LOCATOR_KIND_UDPv4;
			isAutoOp = false;
			batchSize = 10;
			maxFragSize = MAX_UDP_DATA_SIZE;
			heartbeatPeriod = 10;
			nackResponseDelay = 1;
			nackSupperRessionDuration = 1;
			historyCacheCapacity = 50;
			dataChannelFlowCtlBandWidth = 0;
			flowCtlThreshold = 0;
			hbWithDataPerSeqNum = 10;
			readerActiveDuration = 10000;
			maxShmFragSize = 33 * 1024 * 1024;
			enableZeroCopy = false;
			zeroCopyMemorySize = 100 * 1024 * 1024;
			enableZeroCopy = false;
		}


		DataWriterAttributes(GS_BOOL stateful_
			, GS_BOOL withKey_
			, GS_BOOL pushMode_
			, GS_BOOL sync_
			, INT32_T commKind_
			, GS_BOOL isAutoOp_
			, UINT32_T batchSize_
			, UINT32_T maxFragSize_
			, UINT32_T maxShmFragSize_
			, UINT32_T heartbeatPeriod_
			, UINT32_T nackResponseDelay_
			, UINT32_T nackSupperRessionDuration_
			, UINT32_T historyCacheCapacity_
			, UINT32_T dataChannelFlowCtlBandWidth_
			, UINT32_T threshold_
			, UINT32_T hbWithDataPerSeqNum_
		)
			: isStateful(stateful_)
			, isWithKey(withKey_)
			, pushMode(pushMode_)
			, isSync(sync_)
			, commKind(commKind_)
			, isAutoOp(isAutoOp_)
			, batchSize(batchSize_)
			, maxFragSize(maxFragSize_)
			, heartbeatPeriod(heartbeatPeriod_)
			, nackResponseDelay(nackResponseDelay_)
			, nackSupperRessionDuration(nackSupperRessionDuration_)
			, historyCacheCapacity(historyCacheCapacity_)
			, dataChannelFlowCtlBandWidth(dataChannelFlowCtlBandWidth_)
			, flowCtlThreshold(threshold_)
			, hbWithDataPerSeqNum(hbWithDataPerSeqNum_)
			, maxShmFragSize(maxShmFragSize_)
		{
			readerActiveDuration = 10000;
			enableZeroCopy = false;
			zeroCopyMemorySize = 100 * 1024 * 1024;
			enableGroupSend = false;
		}
	};

    class GS_DDS4CPP_API DataWriterQos
    {
        public:
			DataWriterQos()
			{
				resource_limits.max_instances = 10;
				resource_limits.max_samples = 1000;
				resource_limits.max_samples_per_instance = 100;

				durability.kind = VOLATILE_DURABILITY_QOS;

				history.depth = 10;
				history.kind = KEEP_ALL_HISTORY_QOS;

				reliability.kind = RELIABLE_RELIABILITY_QOS;
                
				destination_order.kind = BY_RECEPTION_TIMESTAMP_DESTINATIONORDER_QOS;
				life_span.duration = {0, 0};
				
			}
		
		public:
            EntityFactoryQosPolicy entity_factory;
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
            LifespanQosPolicy life_span;
            UserDataQosPolicy user_data;
            OwnershipQosPolicy ownership;
            OwnershipStrengthQosPolicy ownership_strength;
            WriterDataLifecycleQosPolicy writer_data_lifecycle;

		public:
			DataWriterAttributes attributes;
            
        public:
            //security
            //rtps::DataTagQosPolicy data_tags;
            gstone::PropertyQosPolicy property_;
    };
}
}
__GS_DDS4CPP_END_DECLS

#endif /*__GSTONE_DATAWRITERQOS_API_H*/
