#ifndef __PARTICIPANTBUILTINTOPICDATA_H__
#define __PARTICIPANTBUILTINTOPICDATA_H__

#include "rtps/basetypes/BuiltinTopicKey.h"
#include "qos/QosPolicy.h"

// include the security data
#include "qos/PropertyQosPolicy.h"
#include "rtps/Token.h"
#include "rtps/ParticipantSecurityInfo.h"
#include "rtps/Token.h"
#include "rtps/ParticipantSecurityInfo.h"

namespace gstone
{
	typedef class GS_DDS4CPP_API ParticipantBuiltinTopicData
	{
	public:
		ParticipantBuiltinTopicData() {}
		~ParticipantBuiltinTopicData() {}

		BuiltinTopicKey key;

		UserDataQosPolicy user_data;

	public:
		//@security-7.4.1.4
		//@id(0x1001)
		gstone::security::IdentityToken identity_token;
		//@id(0x0059)
		gstone::PropertyQosPolicy property;
		//@id(0x1002)
		gstone::security::PermissionsToken permissions_token;
		//@id(0x1005)
		gstone::security::ParticipantSecurityInfo security_info;
	}ParticipantBuiltinTopicData_t;
}

#endif
