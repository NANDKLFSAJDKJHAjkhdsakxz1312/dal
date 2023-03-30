/**
*Author: zbf
*Date: 2020/12/23
*Desc: 
*/
#ifndef __GSTONE_INSTANCEHANDLE_API_H
#define __GSTONE_INSTANCEHANDLE_API_H

#include <string>

#include "basetypes/OsTypes.h"
#include "gs_dds_def.h"
#include "rtps/basetypes/Guid.h"


 /*
 Type used to represent the identity of a data-object whose changes in value are
 communicated by the RTPS protocol.
 DDSΪLONG��FASTRTPSΪoctet [16]����FASTRTPS����
 */
//todo octect[16], add a function (void* p, int len) 2 octect[16]
/*
if   key len <= 16
instancehandle  = key
else
instancehandle  = hash(key)
*/

__GS_DDS4CPP_BEGIN_DECLS

namespace DDS
{
	typedef class GS_DDS4CPP_API InstanceHandle
	{
	public:
		octet16 value;

	public:
		InstanceHandle()
		{
			memset(value, 0, 16);
		}

		~InstanceHandle()
		{
		}

		InstanceHandle(octet16 value)
		{
			memcpy(this->value, value, 16);
		}

		InstanceHandle(int int_value)
		{
			memset(value, 0, 16);
			memcpy(this->value, &int_value, sizeof(int));
		}

		InstanceHandle(const gstone::core::GUID &guid)
		{
			memcpy(value, (octet *)guid.guidPrefix.value, 12);
			memcpy(&value[12], (octet *)guid.entityId.entityKey, 3);
			memcpy(&value[15], (octet *)(&guid.entityId.entityKind), 1);
		}

		InstanceHandle(const InstanceHandle &instanceHandle)
		{
			memcpy(value, instanceHandle.value, 16);
		}

		InstanceHandle &operator=(const InstanceHandle &instanceHandle)
		{
			if (this != &instanceHandle)
				memcpy(value, instanceHandle.value, 16);
			return *this;
		}

		bool operator==(const InstanceHandle &handle) const
		{
			if (this == &handle)
				return true;

			return memcmp(value, handle.value, sizeof value) == 0;
		}

		bool operator!=(const InstanceHandle &handle)
		{
			return !(*this == handle);
		}

		uint64_t BKDRHash(char *value, int len)
		{
			uint64_t hash = 0ul;
			uint64_t seed = 131313ul;
			for (int i = 0; i < len; i++)
			{
				hash = hash * seed + *(value + i);
			}
			return hash;
		}

		InstanceHandle(void *buf, unsigned int len)
		{
			memset(value, 0, 16);
			if (len <= sizeof(this->value))
			{
				memcpy(this->value, buf, len);
			}
			else
			{
				uint64_t hash = BKDRHash(static_cast<char *>(buf), len);
				memcpy(value, &hash, sizeof hash);
			}
		}

		inline friend GS_DDS4CPP_API std::ostream &operator<<(std::ostream &out, const InstanceHandle &handle);

	} InstanceHandle_t;

	std::ostream &operator<<(std::ostream &out, const InstanceHandle &handle)
	{
		out << std::hex;
		for (unsigned int i = 0; i < sizeof handle.value; i++)
		{
			out << int(handle.value[i]) << " - ";
		}
		out << std::dec;
		return out;
	}

	GS_DDS4CPP_API inline bool operator<(const InstanceHandle_t &h1, const InstanceHandle_t &h2)
	{
		return memcmp(h1.value, h2.value, 16) < 0;
	}

	struct InstanceHandle_HashFunc
	{
		GS_DDS4CPP_API std::size_t operator()(const InstanceHandle_t &handle) const
		{
			std::string buf(sizeof(handle.value) + 1, '\0');
			memcpy(const_cast<char*>(buf.data()), handle.value, sizeof handle.value);
			return std::hash<std::string>{}(buf);
			// return std::hash<std::string>()(reinterpret_cast<const char*>(static_cast<const unsigned char*>(&handle.value[0])));
		}
	};
}

namespace std 
{
	template<> struct hash<DDS::InstanceHandle> 
	{
		GS_DDS4CPP_API std::size_t operator()(const DDS::InstanceHandle& handle) const 
		{
			std::string buf(sizeof(handle.value) + 1, '\0');
			memcpy(const_cast<char*>(buf.data()), handle.value, sizeof(handle.value));
			
			return std::hash<std::string>{}(buf);
			//return std::hash<std::string>{}(reinterpret_cast<const char*>(static_cast<const unsigned char*>(&handle.value[0])));
		}
	};
}

__GS_DDS4CPP_END_DECLS

#endif /*__GSTONE_INSTANCEHANDLE_API_H*/
