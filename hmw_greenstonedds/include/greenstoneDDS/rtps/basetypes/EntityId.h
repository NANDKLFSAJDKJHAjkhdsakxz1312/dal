/**
*Author: zbf
*Date: 2020/12/23
*Desc: 
*/
#ifndef __GSTONE_ENTITYID_API_H
#define __GSTONE_ENTITYID_API_H


#include <cstring>
#include <ostream>

#include "OsTypes.h"
#include "gs_dds_def.h"

//#define ENTITYID_UNKNOWN {{0x00, 0x00, 0x00}, 0x00}
#define ENTITYID_UNKNOWN 0x00000000

//Predefined EntityIds

//participant
//#define ENTITYID_PARTICIPANT  {{00,00,01},c1}
#define ENTITYID_PARTICIPANT  0x000001c1
//SEDPbuiltinTopicWriter
//#define ENTITYID_SEDP_BUILTIN_TOPICS_ANNOUNCER { {00, 00, 02}, c2}
#define ENTITYID_SEDP_BUILTIN_TOPICS_ANNOUNCER 0x000002c2
//SEDPbuiltinTopicReader
//#define ENTITYID_SEDP_BUILTIN_TOPICS_DETECTOR { {00, 00, 02}, c7}
#define ENTITYID_SEDP_BUILTIN_TOPICS_DETECTOR 0x000002c7
//SEDPbuiltinPublicationsWriter
//#define ENTITYID_SEDP_BUILTIN_PUBLICATIONS_ANNOUNCER { {00, 00, 03}, c2}
#define ENTITYID_SEDP_BUILTIN_PUBLICATIONS_ANNOUNCER 0x000003c2
//SEDPbuiltinPublicationsReader
//#define ENTITYID_SEDP_BUILTIN_PUBLICATIONS_DETECTOR {{00,00,03},c7}
#define ENTITYID_SEDP_BUILTIN_PUBLICATIONS_DETECTOR 0x000003c7
//SEDPbuiltinSubscriptionsWriter
//#define ENTITYID_SEDP_BUILTIN_SUBSCRIPTIONS_ANNOUNCER { {00, 00, 04}, c2}
#define ENTITYID_SEDP_BUILTIN_SUBSCRIPTIONS_ANNOUNCER 0x000004c2
//SEDPbuiltinSubscriptionsReader
//#define ENTITYID_SEDP_BUILTIN_SUBSCRIPTIONS_DETECTOR { {00, 00, 04}, c7}
#define ENTITYID_SEDP_BUILTIN_SUBSCRIPTIONS_DETECTOR 0x000004c7
//SPDPbuiltinParticipantWriter
//#define ENTITYID_SPDP_BUILTIN_PARTICIPANT_ANNOUNCER { {00, 01, 00}, c2}
#define ENTITYID_SPDP_BUILTIN_RTPSPARTICIPANT_WRITER 0x000100c2
//SPDPbuiltinParticipantReader
//#define ENTITYID_SPDP_BUILTIN_PARTICIPANT_DETECTOR { {00, 01, 00}, c7}
#define ENTITYID_SPDP_BUILTIN_RTPSPARTICIPANT_READER 0x000100c7
//BuiltinParticipantMessageWriter
//#define ENTITYID_P2P_BUILTIN_PARTICIPANT_MESSAGE_WRITER {{00,02,00},c2}
#define ENTITYID_P2P_BUILTIN_PARTICIPANT_MESSAGE_WRITER 0x000200c2
//BuiltinParticipantMessageReader
//#define ENTITYID_P2P_BUILTIN_PARTICIPANT_MESSAGE_READER { { 00,02,00 },c7 }
#define ENTITYID_P2P_BUILTIN_PARTICIPANT_MESSAGE_READER 0x000200c7


//define the security entityid(builtin datawriter/datareader)
#define ENTITYID_SEDP_BUILTIN_PUBLICATIONS_SECURE_WRITER 0xff0003c2
#define ENTITYID_SEDP_BUILTIN_PUBLICATIONS_SECURE_READER 0xff0003c7
#define ENTITYID_SEDP_BUILTIN_SUBSCRIPTIONS_SECURE_WRITER 0xff0004c2
#define ENTITYID_SEDP_BUILTIN_SUBSCRIPTIONS_SECURE_READER 0xff0004c7
#define ENTITYID_P2P_BUILTIN_PARTICIPANT_MESSAGE_SECURE_WRITER 0xff0200c2
#define ENTITYID_P2P_BUILTIN_PARTICIPANT_MESSAGE_SECURE_READER 0xff0200c7
#define ENTITYID_P2P_BUILTIN_PARTICIPANT_STATELESS_WRITER 0x000201c3
#define ENTITYID_P2P_BUILTIN_PARTICIPANT_STATELESS_READER 0x000201c4
#define ENTITYID_P2P_BUILTIN_PARTICIPANT_VOLATILE_SECURE_WRITER 0xff0202c3
#define ENTITYID_P2P_BUILTIN_PARTICIPANT_VOLATILE_SECURE_READER 0xff0202c4
#define ENTITYID_SPDP_RELIABLE_BUILTIN_PARTICIPANT_SECURE_WRITER 0xff0101c2
#define ENTITYID_SPDP_RELIABLE_BUILTIN_PARTICIPANT_SECURE_READER 0xff0101c7

//kind of entity

//user-defined entity
#define ENTITYKIND_USERDEFINED_UNKNOWN 0x00
//#define ENTITYKIND_PARTICIPANT N/A
#define ENTITYKIND_USERDEFINED_WRITER_WITH_KEY 0x02
#define ENTITYKIND_USERDEFINED_WRITER_ON_KEY 0x03
#define ENTITYKIND_USERDEFINED_READER_NO_KEY 0x04
#define ENTITYKIND_USERDEFINED_READER_WITH_KEY 0x07
#define ENTITYKIND_USERDEFINED_WRITER_GROUP 0x08
#define ENTITYKIND_USERDEFINED_READER_GROUP 0x09

//built-in entity
#define ENTITYKIND_BUILTIN_UNKNOWN 0xc0
#define ENTITYKIND_BUILTIN_PARTICIPANT 0xc1
#define ENTITYKIND_BUILTIN_WRITER_WITH_KEY 0xc2
#define ENTITYKIND_BUILTIN_WRITER_ON_KEY 0xc3
#define ENTITYKIND_BUILTIN_READER_NO_KEY 0xc4
#define ENTITYKIND_BUILTIN_READER_WITH_KEY 0xc7
#define ENTITYKIND_BUILTIN_WRITER_GROUP 0xc8
#define ENTITYKIND_BUILTIN_READER_GROUP 0xc9

//todo ��С��

__GS_DDS4CPP_BEGIN_DECLS

typedef struct GS_DDS4CPP_API EntityId
{
	octet entityKey[3];
	octet entityKind;

	EntityId() 
	{
		INT32_T unknow = ENTITYID_UNKNOWN;
		memcpy(static_cast<void*>(&entityKey[0]), &unknow, sizeof entityKey);
		memcpy(reinterpret_cast<void*>(&entityKind), reinterpret_cast<void*>(reinterpret_cast<octet*>(&unknow) + 3), sizeof entityKind);
	}

	EntityId(octet key[3], octet kind)
		: entityKind(kind)
	{
		memcpy(entityKey, key, sizeof entityKey);
	}

	EntityId(octet value[4])
	{
		memcpy(entityKey, value, sizeof entityKey);
		entityKind = value[3];
	}

	EntityId(INT32_T value)
	{
		//memcpy(static_cast<void*>(&entityKey[0]), &value, sizeof entityKey);
		//memcpy(reinterpret_cast<void*>(&entityKind), reinterpret_cast<void*>(reinterpret_cast<octet*>(&value) + 3), sizeof entityKind);
		this->entityKey[0] = ((value >> 24) & 0x00ff);
		this->entityKey[1] = ((value >> 16) & 0x00ff);
		this->entityKey[2] = ((value >> 8) & 0x00ff);
		this->entityKind = (value & 0x00ff);
	}

	EntityId& operator=(const EntityId& entityId)
	{
		if (this != & entityId)
		{
			memcpy(reinterpret_cast<void*>(&entityKey[0]), reinterpret_cast<void*>(const_cast<octet*>(&entityId.entityKey[0])), sizeof entityKey);
			entityKind = entityId.entityKind;
		}
		return *this;
	}

	~EntityId() 
	{
	
	}

	INT32_T intValue() const
	{
		INT32_T result = 0;
		result |= entityKey[0] << 24;
		result |= entityKey[1] << 16;
		result |= entityKey[2] << 8;
		result |= entityKind;
		//memcpy(reinterpret_cast<void*>(reinterpret_cast<octet*>(&result) + 3),reinterpret_cast<void*>(const_cast<octet*>(&entityKind)),  sizeof entityKind);
		return result;
	}

	GS_BOOL operator==(const EntityId& entityId)
	{
		return entityKind == entityId.entityKind && 
			(memcmp(reinterpret_cast<const char*>(&entityKey[0]), reinterpret_cast<const char*>(&entityId.entityKey[0]), sizeof entityKey) == 0);
	}

	GS_BOOL operator!=(const EntityId& entityId)
	{
		return entityKind != entityId.entityKind ||
			(memcmp(reinterpret_cast<const char*>(&entityKey[0]), reinterpret_cast<const char*>(&entityId.entityKey[0]), sizeof entityKey) != 0);
	}

	friend GS_DDS4CPP_API std::ostream& operator<<(std::ostream& out, const EntityId& entityId);

	GS_BOOL is_buildin()
	{
		UINT32_T value = intValue();
		if (value == ENTITYID_PARTICIPANT
			|| value == ENTITYID_SEDP_BUILTIN_TOPICS_ANNOUNCER
			|| value == ENTITYID_SEDP_BUILTIN_TOPICS_DETECTOR
			|| value == ENTITYID_SEDP_BUILTIN_PUBLICATIONS_ANNOUNCER
			|| value == ENTITYID_SEDP_BUILTIN_PUBLICATIONS_DETECTOR
			|| value == ENTITYID_SEDP_BUILTIN_SUBSCRIPTIONS_ANNOUNCER
			|| value == ENTITYID_SEDP_BUILTIN_SUBSCRIPTIONS_DETECTOR
			|| value == ENTITYID_SPDP_BUILTIN_RTPSPARTICIPANT_WRITER
			|| value == ENTITYID_SPDP_BUILTIN_RTPSPARTICIPANT_READER
			|| value == ENTITYID_P2P_BUILTIN_PARTICIPANT_MESSAGE_WRITER
			|| value == ENTITYID_P2P_BUILTIN_PARTICIPANT_MESSAGE_READER
			|| value == ENTITYID_SEDP_BUILTIN_PUBLICATIONS_SECURE_WRITER
			|| value == ENTITYID_SEDP_BUILTIN_PUBLICATIONS_SECURE_READER
			|| value == ENTITYID_SEDP_BUILTIN_SUBSCRIPTIONS_SECURE_WRITER
			|| value == ENTITYID_SEDP_BUILTIN_SUBSCRIPTIONS_SECURE_READER
			|| value == ENTITYID_P2P_BUILTIN_PARTICIPANT_MESSAGE_SECURE_WRITER
			|| value == ENTITYID_P2P_BUILTIN_PARTICIPANT_MESSAGE_SECURE_READER
			|| value == ENTITYID_P2P_BUILTIN_PARTICIPANT_STATELESS_WRITER
			|| value == ENTITYID_SPDP_RELIABLE_BUILTIN_PARTICIPANT_SECURE_WRITER
			|| value == ENTITYID_SPDP_RELIABLE_BUILTIN_PARTICIPANT_SECURE_READER
			)
		{
			return true;
		}
		return false;
	}

}EntityId_t;

GS_DDS4CPP_API inline bool operator ==(
	const EntityId_t& id1,
	const EntityId_t& id2)
{
	for (uint8_t i = 0; i < 3; ++i)
	{
		if (id1.entityKey[i] != id2.entityKey[i])
		{
			return false;
		}
	}
	return id1.entityKind == id2.entityKind;
}

inline std::ostream& operator<<(std::ostream& out, const EntityId& entityId)
{
	//int key = 0;
	//memcpy(&key, entityId.entityKey, sizeof entityId.entityKey);
	//out << "kind:0x" << std::hex << (int)(entityId.entityKind) << ", key:0x" << key << std::dec;
	out << "kind:0x" << std::hex << (INT32_T)(entityId.entityKind) << ", key:0x" << (INT32_T)entityId.entityKey[0]<<" "<<(INT32_T)entityId.entityKey[1]<<" "<<(INT32_T)entityId.entityKey[2]<< std::dec;
	return out;
}

namespace std {
 	template <>
	struct hash<EntityId_t>
	{
		GS_DDS4CPP_API std::size_t operator()(
			const EntityId_t& k) const
		{
			// recover the participant entity counter
			octet value[4];

#if __BIG_ENDIAN__
			value[3] = k.value[2];
			value[2] = k.value[1];
			value[1] = k.value[0];
			value[0] = 0;
#else
			value[3] = 0;
			value[2] = k.entityKey[0];
			value[1] = k.entityKey[1];
			value[0] = k.entityKey[2];
#endif
			return static_cast<std::size_t>(*reinterpret_cast<const uint32_t*>(&value));
		}

	};

} // namespace std

/*
The GroupDigest_t is computed from an EntityIdSet_t by first computing a 128 bit MD5 Digest (IETF RFC
1321) applied to the CDR Big-Endian serialization of the structure EntityIdSet_t. The GroupDigest_t is the
leading 4 octets of the MD5 Digest.

The empty group is represented by a zero value of the GroupDigest_t. It is not computed as the hash of the
serialized empty sequence.
*/
typedef EntityId_t GroupDigest;
typedef GroupDigest GroupDigest_t;

__GS_DDS4CPP_END_DECLS

#endif /*__GSTONE_ENTITYID_API_H*/
