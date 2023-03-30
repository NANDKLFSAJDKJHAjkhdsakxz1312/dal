/**
*Author: zbf
*Date: 2020/12/23
*Desc: 
*/
#ifndef __GSTONE_PARTICIPANTATTRIBUTES_API_H
#define __GSTONE_PARTICIPANTATTRIBUTES_API_H

//#include "../basetypes/BaseType.h"
#include "basetypes/OsTypes.h"
//#include "basetypes/GuidPrefix.h"
#include "PortParameters.h"
#include "Duration.h"
#include "rtps/Locator.h"
#include "gs_dds_def.h"


typedef enum RecvMode
{
	AsyncRecvMode = 0,
	SynchRecvMode
}RecvMode_t;

#define DEFAULT_RTPS_PARTICIPANT_ID 0xFFFFFFFF

__GS_DDS4CPP_BEGIN_DECLS

class GS_DDS4CPP_API SPDPAttributes
{
    public:

        UINT32_T domainId = 0;

		//std::string domainTag = "DefaultTag";
		std::string domainTag = "";
		
		PortParameters portParam;

		Duration_t period = { 3, 0 };

		Duration_t leaseDuration = { 30, 0 };

        //!Metatraffic Unicast Locator List
        LocatorList_t metatrafficUnicastLocatorList;

        //!Metatraffic Multicast Locator List.
        LocatorList_t metatrafficMulticastLocatorList;

		LocatorList_t defaultRemoteUnicastLocatorList;

		LocatorList_t defaultRemoteMulticastLocatorList;

		SPDPAttributes() = default;

        virtual ~SPDPAttributes() = default;
};

class GS_DDS4CPP_API SimpleEDPAttributes
{
public:
	bool use_DataWriters;

	bool use_DataReaders;

	Duration_t heartbeatResponseDelay;
	Duration_t heartbeatSuppressionDuration;

	Duration_t heartbeatPeriod;
	Duration_t nackResponseDelay;
	Duration_t nackSuppressionDuration;

	SimpleEDPAttributes()
		: use_DataWriters(true)
		, use_DataReaders(true)
	{
		heartbeatResponseDelay.setMillisecond(100);
		heartbeatSuppressionDuration.setMillisecond(1);

		heartbeatPeriod.setMillisecond(200);
		nackResponseDelay.setMillisecond(5);
		nackSuppressionDuration.setMillisecond(1);
	}

	bool operator==(const SimpleEDPAttributes& b) const
	{
		return (this->use_DataWriters == b.use_DataWriters) &&
			(this->use_DataReaders == b.use_DataReaders);
	}
};

class GS_DDS4CPP_API ParticipantAttributes
{
public:

	ParticipantAttributes()
		: heartbeatPeriod(200)
	{
		participantID = DEFAULT_RTPS_PARTICIPANT_ID;
		useBuiltinTransports = true;
		useWLP = false;
		shared_memory_size = 100 * 1024 * 1024;
		useIpv6 = false;
		useXtypes = false;
	}

	virtual ~ParticipantAttributes() {}

	LocatorList_t defaultUnicastLocatorList;	//Local userTraffic UnicastLocatorList

	LocatorList_t defaultMulticastLocatorList;	//Local userTraffic MulticastLocatorList
	
	//GuidPrefix_t prefix;

	//ProtocolVersion_t protocolVersion = PROTOCOLVERSION_2_4;

	//VendorId_t vendorId = VENDORID_GREEMSTONE;

	SPDPAttributes spdpAttributes;

	SimpleEDPAttributes sedpAttributes;

	UINT32_T participantID;

	RecvMode_t recvMode = AsyncRecvMode;

	bool useBuiltinTransports;
	bool useWLP;
	bool useIpv6;

	UINT32_T heartbeatPeriod;//ms

	UINT32_T shared_memory_size;

	bool useXtypes;

	void *sec_handle_ = nullptr;

	bool enable_monitoring = false;
	bool enable_distlog = false;
private:
};

__GS_DDS4CPP_END_DECLS

#endif /*__GSTONE_PARTICIPANTATTRIBUTES_API_H*/
