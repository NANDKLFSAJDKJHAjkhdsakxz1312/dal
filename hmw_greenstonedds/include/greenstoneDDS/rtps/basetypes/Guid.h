/**
 *Author: zbf
 *Date: 2020/12/23
 *Desc:
 */
#ifndef __GSTONE_GUID_API_H
#define __GSTONE_GUID_API_H

#include "EntityId.h"
#include "GuidPrefix.h"
#include "gs_dds_def.h"

#define GUID_UNKNOWN                         \
	{                                        \
		GUIDPREFIX_UNKNOWN, ENTITYID_UNKNOWN \
	}

__GS_DDS4CPP_BEGIN_DECLS

namespace gstone
{
	namespace core
	{
		class GS_DDS4CPP_API GUID
		{
		public:
			GuidPrefix_t guidPrefix;
			EntityId_t entityId;

		public:
			GUID()
			{
			}

			GUID(const GuidPrefix_t &guidPrefix, const EntityId_t &entityId)
				: guidPrefix(guidPrefix), entityId(entityId)
			{
			}

			GUID(const GUID &guid)
				: guidPrefix(guid.guidPrefix), entityId(guid.entityId)
			{
			}

			GUID &operator=(const GUID &guid)
			{
				guidPrefix = guid.guidPrefix;
				entityId = guid.entityId;
				return *this;
			}

			~GUID()
			{
			}

			GS_BOOL operator==(const GUID &guid)
			{
				return (guidPrefix == guid.guidPrefix && entityId == guid.entityId);
			}

			std::string guid2str(const GUID &guid) const
			{
				std::string str(16, '\0');
				int index = 0;
				memcpy((void *)str.data(), &guid.guidPrefix, sizeof(guid.guidPrefix));
				index += sizeof(guid.guidPrefix);
				memcpy((void *)(str.data() + index), &guid.entityId.entityKey, sizeof(guid.entityId.entityKey));
				index += sizeof(guid.entityId.entityKey);
				memcpy((void *)(str.data() + index), &guid.entityId.entityKind, sizeof(guid.entityId.entityKind));
				index += sizeof(guid.entityId.entityKind);
				return str;
			}

			GS_BOOL operator<(const GUID &guid) const
			{
				return guid2str(*this) < guid2str(guid);
			}


			void toOctect16(octet oct[16]) const
			{
				memcpy(oct, guidPrefix.value, sizeof guidPrefix.value);
				memcpy(oct + sizeof(guidPrefix.value), entityId.entityKey, sizeof entityId.entityKey);
				oct[15] = entityId.entityKind;
			}

			void fromOctect16(octet oct[16])
			{
				memcpy(guidPrefix.value, oct, sizeof guidPrefix.value);
				memcpy(entityId.entityKey, oct + sizeof guidPrefix.value, sizeof entityId.entityKey);
				entityId.entityKind = oct[15];
			}

			inline friend GS_DDS4CPP_API std::ostream &operator<<(std::ostream &out, const GUID &guid)
			{
				out << "prefix: " << guid.guidPrefix << ", entityId:" << guid.entityId;
				return out;
			}

		};

		GS_DDS4CPP_API inline bool operator==(
			const GUID &g1,
			const GUID &g2)
		{
			if (g1.guidPrefix == g2.guidPrefix && g1.entityId == g2.entityId)
			{
				return true;
			}
			else
			{
				return false;
			}
		}
	}
}

namespace std
{
	template <>
	struct hash<gstone::core::GUID>
	{
		GS_DDS4CPP_API std::size_t operator()(
			const gstone::core::GUID &k) const
		{
			std::string guidPrefix = (char *)k.guidPrefix.value;
			std::string entityKey = (char *)k.entityId.entityKey;

			return hash<string>()(guidPrefix) ^ hash<string>()(entityKey);
		}
	};

} // namespace std

__GS_DDS4CPP_END_DECLS

#endif /*__GSTONE_GUID_API_H*/
