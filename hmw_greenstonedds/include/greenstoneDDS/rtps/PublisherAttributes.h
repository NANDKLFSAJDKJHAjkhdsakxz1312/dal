/**
*Author: zbf
*Date: 2020/12/23
*Desc: 
*/
#ifndef __GSTONE_PUBLISHERATTRIBUTES_API_H
#define __GSTONE_PUBLISHERATTRIBUTES_API_H

#include "qos/QosPolicy.h"
//#include "../../../DCPS/src/dds/qos/QosPolicy.h"
#include "basetypes/EnumType.h"
//for LOCATOR_KIND_UDPv4
#include "rtps/Locator.h"
#include "gs_dds_def.h"

#define MAX_UDP_DATA_SIZE 65507

__GS_DDS4CPP_BEGIN_DECLS

class GS_DDS4CPP_API PublisherAttributes
{
public:
	bool isStateful;
	bool isReliable;
	bool isWithKey;
	bool pushMode;
	bool isSync;
	WriterAsyncType asyncType;
	//! Liveliness kind
	LivelinessQosPolicyKind liveliness_kind_;

	//! Liveliness lease duration
	Duration_t liveliness_lease_duration;

	//default udp4
	int commKind;
	//default true
	bool isAutoOp;
	UINT32_T batchSize;
	UINT32_T maxFragSize;
	UINT32_T nackResponseDelay;//ms
	UINT32_T nackSupperRessionDuration;//ms
	UINT32_T historyCacheCapacity;

	UINT32_T syncChannelFlowCtlBandWidth;
	UINT32_T pushChannelFlowCtlBandWidth;
	UINT32_T repairChannelFlowCtlBandWidth;
	UINT32_T rlChannelFlowCtlBandWidth;
	UINT32_T hbWithDataPerSeqNum;

public:
	PublisherAttributes()
	{
		isStateful = false;
		isReliable = false;
		isWithKey  = false;
		pushMode   = false;
		isSync = false;
		asyncType = AsyncNewType;
		liveliness_kind_ = AUTOMATIC_LIVELINESS_QOS;
		liveliness_lease_duration.setMillisecond(10000);
		commKind = LOCATOR_KIND_UDPv4;
		isAutoOp = true;
		batchSize = 10;
		//batchSize = 1;
		maxFragSize = MAX_UDP_DATA_SIZE;
		nackResponseDelay = 200;
		nackSupperRessionDuration = 600;
		historyCacheCapacity = 50;
		syncChannelFlowCtlBandWidth = 0;
		pushChannelFlowCtlBandWidth = 0;
		repairChannelFlowCtlBandWidth = 0;
		rlChannelFlowCtlBandWidth = 0;
		hbWithDataPerSeqNum = 0;
	}


	PublisherAttributes(bool stateful
		, bool reliable
		, bool withKey
		, bool pushMode
		, bool sync
		, WriterAsyncType asyncType
		, int commKind
		, bool isAutoOp
		, UINT32_T batchSize
		, UINT32_T maxFragSize
		, UINT32_T nackResponseDelay
		, UINT32_T nackSupperRessionDuration
		, UINT32_T historyCacheCapacity
		, UINT32_T syncChannelFlowCtlBandWidth
		, UINT32_T pushChannelFlowCtlBandWidth
		, UINT32_T repairChannelFlowCtlBandWidth
		, UINT32_T rlChannelFlowCtlBandWidth
		, UINT32_T hbWithDataPerSeqNum
	)
		: isStateful(stateful)
		, isReliable(reliable)
		, isWithKey(withKey)
		, pushMode(pushMode)
		, isSync(sync)
		, asyncType(asyncType)
		, commKind(commKind)
		, isAutoOp(isAutoOp)
		, batchSize(batchSize)
		, maxFragSize(maxFragSize)
		, nackResponseDelay(nackResponseDelay)
		, nackSupperRessionDuration(nackSupperRessionDuration)
		, historyCacheCapacity(historyCacheCapacity)
		, syncChannelFlowCtlBandWidth(syncChannelFlowCtlBandWidth)
		, pushChannelFlowCtlBandWidth(pushChannelFlowCtlBandWidth)
		, repairChannelFlowCtlBandWidth(repairChannelFlowCtlBandWidth)
		, rlChannelFlowCtlBandWidth(rlChannelFlowCtlBandWidth)
		, hbWithDataPerSeqNum(hbWithDataPerSeqNum)
	{
	
	}
};

__GS_DDS4CPP_END_DECLS

#endif /*__GSTONE_PUBLISHERATTRIBUTES_API_H*/
