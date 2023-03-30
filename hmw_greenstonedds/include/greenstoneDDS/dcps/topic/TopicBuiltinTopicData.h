/**
 *Author: zbf
 *Date: 2021/06/02
 *Desc:
 */
#ifndef __GSTONE_TOPICBUILTINTOPICDATA_H
#define __GSTONE_TOPICBUILTINTOPICDATA_H

#include "rtps/basetypes/BuiltinTopicKey.h"
#include "qos/QosPolicy.h"

namespace gstone
{
	typedef class GS_DDS4CPP_API TopicBuiltinTopicData
	{
	public:
		// virtual DdsCdr& serialize(DdsCdr& cdr) const;
		// virtual DdsCdr& deserialize(DdsCdr& cdr);
		BuiltinTopicKey key;
		std::string name;
		std::string type_name;

		TopicDataQosPolicy topic_data;
		LivelinessQosPolicy liveliness;
	}TopicBuiltinTopicData_t;
}

#endif /*__GSTONE_TOPICBUILTINTOPICDATA_H*/
