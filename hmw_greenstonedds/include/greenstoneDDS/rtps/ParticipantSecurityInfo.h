/**
*Author: zbf
*Date: 2020/12/11
*Desc:
*/
#ifndef __GSTONE_PARTICIPANTSECURITYINFO_H
#define __GSTONE_PARTICIPANTSECURITYINFO_H

#include "Security_types.h"

class DdsCdr;

namespace gstone
{
	namespace security
	{

		typedef guint32_t PluginParticipantSecurityAttributesMask;

#define PLUGIN_PARTICIPANT_SECURITY_ATTRIBUTES_FLAG_IS_RTPS_ENCRYPTED                  (0x00000001UL << 0)
#define PLUGIN_PARTICIPANT_SECURITY_ATTRIBUTES_FLAG_BUILTIN_IS_DISCOVERY_ENCRYPTED     (0x00000001UL << 1)
#define PLUGIN_PARTICIPANT_SECURITY_ATTRIBUTES_FLAG_IS_LIVELINESS_ENCRYPTED            (0x00000001UL << 2)
#define PLUGIN_PARTICIPANT_SECURITY_ATTRIBUTES_FLAG_IS_RTPS_ORIGIN_AUTHENTICATED       (0x00000001UL << 3)
#define PLUGIN_PARTICIPANT_SECURITY_ATTRIBUTES_FLAG_IS_DISCOVERY_ORIGIN_AUTHENTICATED  (0x00000001UL << 4)
#define PLUGIN_PARTICIPANT_SECURITY_ATTRIBUTES_FLAG_IS_LIVELINESS_ORIGIN_AUTHENTICATED (0x00000001UL << 5)

#define PLUGIN_PARTICIPANT_SECURITY_ATTRIBUTES_FLAG_IS_VALID                           (0x00000001UL << 31)
#define PARTICIPANT_SECURITY_INFO_DEFAULT_ATTRIBUTES {0, 0}

		struct GS_DDS4CPP_API PluginParticipantSecurityAttributes
		{
			PluginParticipantSecurityAttributes() :
				is_rtps_encrypted(false), is_discovery_encrypted(false), is_liveliness_encrypted(false),
				is_rtps_origin_authenticated(false), is_discovery_origin_authenticated(false),
				is_liveliness_origin_authenticated(false)
			{}

			explicit PluginParticipantSecurityAttributes(const PluginParticipantSecurityAttributesMask mask) :
				is_rtps_encrypted((mask & PLUGIN_PARTICIPANT_SECURITY_ATTRIBUTES_FLAG_IS_RTPS_ENCRYPTED) != 0),
				is_discovery_encrypted((mask & PLUGIN_PARTICIPANT_SECURITY_ATTRIBUTES_FLAG_BUILTIN_IS_DISCOVERY_ENCRYPTED) != 0),
				is_liveliness_encrypted((mask & PLUGIN_PARTICIPANT_SECURITY_ATTRIBUTES_FLAG_IS_LIVELINESS_ENCRYPTED) != 0),
				is_rtps_origin_authenticated((mask & PLUGIN_PARTICIPANT_SECURITY_ATTRIBUTES_FLAG_IS_RTPS_ORIGIN_AUTHENTICATED) != 0),
				is_discovery_origin_authenticated((mask & PLUGIN_PARTICIPANT_SECURITY_ATTRIBUTES_FLAG_IS_DISCOVERY_ORIGIN_AUTHENTICATED) != 0),
				is_liveliness_origin_authenticated((mask & PLUGIN_PARTICIPANT_SECURITY_ATTRIBUTES_FLAG_IS_LIVELINESS_ORIGIN_AUTHENTICATED) != 0)
			{}

			gbool_t is_rtps_encrypted;

			gbool_t is_discovery_encrypted;

			gbool_t is_liveliness_encrypted;

			gbool_t is_rtps_origin_authenticated;

			gbool_t is_discovery_origin_authenticated;

			gbool_t is_liveliness_origin_authenticated;

			inline PluginParticipantSecurityAttributesMask mask() const
			{
				PluginParticipantSecurityAttributesMask rv = PLUGIN_PARTICIPANT_SECURITY_ATTRIBUTES_FLAG_IS_VALID;
				if (is_rtps_encrypted)
				{
					rv |= PLUGIN_PARTICIPANT_SECURITY_ATTRIBUTES_FLAG_IS_RTPS_ENCRYPTED;
				}
				if (is_discovery_encrypted)
				{
					rv |= PLUGIN_PARTICIPANT_SECURITY_ATTRIBUTES_FLAG_BUILTIN_IS_DISCOVERY_ENCRYPTED;
				}
				if (is_liveliness_encrypted)
				{
					rv |= PLUGIN_PARTICIPANT_SECURITY_ATTRIBUTES_FLAG_IS_LIVELINESS_ENCRYPTED;
				}
				if (is_rtps_origin_authenticated)
				{
					rv |= PLUGIN_PARTICIPANT_SECURITY_ATTRIBUTES_FLAG_IS_RTPS_ORIGIN_AUTHENTICATED;
				}
				if (is_discovery_origin_authenticated)
				{
					rv |= PLUGIN_PARTICIPANT_SECURITY_ATTRIBUTES_FLAG_IS_DISCOVERY_ORIGIN_AUTHENTICATED;
				}
				if (is_liveliness_origin_authenticated)
				{
					rv |= PLUGIN_PARTICIPANT_SECURITY_ATTRIBUTES_FLAG_IS_LIVELINESS_ORIGIN_AUTHENTICATED;
				}
				return rv;
			}
		};

		typedef guint32_t ParticipantSecurityAttributesMask;

		//security(8.2.4.5)
#define PARTICIPANT_SECURITY_ATTRIBUTES_FLAG_IS_RTPS_PROTECTED       (0x00000001UL << 0)
#define PARTICIPANT_SECURITY_ATTRIBUTES_FLAG_IS_DISCOVERY_PROTECTED  (0x00000001UL << 1)
#define PARTICIPANT_SECURITY_ATTRIBUTES_FLAG_IS_LIVELINESS_PROTECTED (0x00000001UL << 2)
#define PARTICIPANT_SECURITY_ATTRIBUTES_FLAG_IS_VALID                (0x00000001UL << 31)

		struct GS_DDS4CPP_API ParticipantSecurityAttributes
		{
			ParticipantSecurityAttributes() :
				allow_unauthenticated_participants(false), is_access_protected(true),
				is_rtps_protected(false), is_discovery_protected(false), is_liveliness_protected(false),
				plugin_participant_attributes(0UL)
			{}

			ParticipantSecurityAttributes& operator=(const ParticipantSecurityAttributes& _other)
			{
				if (this != &_other)
				{
					this->allow_unauthenticated_participants = _other.allow_unauthenticated_participants;
					this->is_access_protected = _other.is_access_protected;
					this->is_rtps_protected = _other.is_rtps_protected;
					this->is_discovery_protected = _other.is_discovery_protected;
					this->is_liveliness_protected = _other.is_liveliness_protected;
					this->plugin_participant_attributes = _other.plugin_participant_attributes;
				}

				return *this;
			}
			explicit ParticipantSecurityAttributes(const ParticipantSecurityAttributesMask mask) :
				allow_unauthenticated_participants(false), is_access_protected(true),
				is_rtps_protected((mask & PARTICIPANT_SECURITY_ATTRIBUTES_FLAG_IS_RTPS_PROTECTED) != 0),
				is_discovery_protected((mask & PARTICIPANT_SECURITY_ATTRIBUTES_FLAG_IS_DISCOVERY_PROTECTED) != 0),
				is_liveliness_protected((mask & PARTICIPANT_SECURITY_ATTRIBUTES_FLAG_IS_LIVELINESS_PROTECTED) != 0),
				plugin_participant_attributes(0UL)
			{}

			gbool_t allow_unauthenticated_participants;

			gbool_t is_access_protected;

			gbool_t is_rtps_protected;

			gbool_t is_discovery_protected;

			gbool_t is_liveliness_protected;

			PluginParticipantSecurityAttributesMask plugin_participant_attributes;

			//security(8.4.2.4)
			//Additional properties to add to the participant_properties parameter passed to the CryptoKeyFactory operation register_local_participant. See 8.5.1.7.1.
			//PropertySeq ac_participant_properties

			inline ParticipantSecurityAttributesMask mask() const
			{
				ParticipantSecurityAttributesMask rv = PARTICIPANT_SECURITY_ATTRIBUTES_FLAG_IS_VALID;
				if (is_rtps_protected)
				{
					rv |= PARTICIPANT_SECURITY_ATTRIBUTES_FLAG_IS_RTPS_PROTECTED;
				}
				if (is_discovery_protected)
				{
					rv |= PARTICIPANT_SECURITY_ATTRIBUTES_FLAG_IS_DISCOVERY_PROTECTED;
				}
				if (is_liveliness_protected)
				{
					rv |= PARTICIPANT_SECURITY_ATTRIBUTES_FLAG_IS_LIVELINESS_PROTECTED;
				}
				return rv;
			}

			inline gbool_t match(const ParticipantSecurityAttributesMask remoteMask,
			                     const PluginParticipantSecurityAttributesMask remotePluginMask) const
			{
				return security_mask_matches(mask(), remoteMask) &&
				       security_mask_matches(plugin_participant_attributes, remotePluginMask);
			}

			inline gbool_t security_mask_matches(const guint32_t& _local_mask, const guint32_t& _remote_mask) const
			{
				if (((_local_mask & (1UL << 31)) == 0) || ((_remote_mask & (1UL << 31)) == 0))
				{
					return true;
				}

				return _local_mask == _remote_mask;
			}

			//extends opeation,retrive the plugin information
			inline gbool_t check_plugin_attributes(const PluginParticipantSecurityAttributesMask& _mask) const
			{
				return ((this->plugin_participant_attributes & _mask) != 0);
			}

		};

		//@security-7.2.7,
		///The plugin_participant_security_attributes are apaque ot the DDS middleware,so define the mask for the memeber
		///The important purpose is allowing the middleware to make matching decisions use this memeber without interpreting it.
		struct GS_DDS4CPP_API  ParticipantSecurityInfo
		{
			ParticipantSecurityAttributesMask participant_security_attributes;
			PluginParticipantSecurityAttributesMask plugin_participant_security_attributes;

			//@extends
			virtual DdsCdr& serialize(DdsCdr& _cdr) const;
			virtual DdsCdr& deserialize(DdsCdr& _cdr);
		};

		typedef ParticipantSecurityInfo ParticipantSecurityInfo_t;

	}
}

typedef gstone::security::ParticipantSecurityInfo ParticipantSecurityInfo;

#endif /*__GSTONE_PARTICIPANTSECURITYINFO_H*/
