#ifndef __PUBLICATIONBUILTINTOPICDATA_H__
#define __PUBLICATIONBUILTINTOPICDATA_H__

#include "rtps/basetypes/BuiltinTopicKey.h"
#include "qos/QosPolicy.h"
#include "xtypes/TypeIdentifier.h"
#include "xtypes/TypeObject.h"

using TypeIdV1 = dds::xtypes::TypeIdentifier;
using TypeObjectV1 = dds::xtypes::TypeObject;
using TypeInformation = dds::xtypes::TypeInformation;

namespace gstone
{
	typedef class GS_DDS4CPP_API PublicationBuiltinTopicData
	{
	public:
		PublicationBuiltinTopicData() {}
		~PublicationBuiltinTopicData() {}

		BuiltinTopicKey key;
		BuiltinTopicKey participant_key;
		std::string topic_name;
		std::string type_name;

		/* optional qos */
		UserDataQosPolicy user_data;
		TopicDataQosPolicy topic_data;
		GroupDataQosPolicy group_data;

		DurabilityQosPolicy durability;
		DurabilityServiceQosPolicy durability_service;
		DeadlineQosPolicy deadline;
		LatencyBudgetQosPolicy latency_budget;
		LivelinessQosPolicy liveliness;
		ReliabilityQosPolicy reliability;
		LifespanQosPolicy lifespan;
		TimeBasedFilterQosPolicy time_based_filter;
		OwnershipQosPolicy ownership;
		OwnershipStrengthQosPolicy ownership_strength;
		DestinationOrderQosPolicy destination_order;
		PresentationQosPolicy presentation;
		PartitionQosPolicy partition;

		/* dynamic type */
        	TypeIdV1 type_id_;
       		TypeObjectV1 type_;
		TypeInformation type_information_;
	}PublicationBuiltinTopicData_t;
}

#endif
