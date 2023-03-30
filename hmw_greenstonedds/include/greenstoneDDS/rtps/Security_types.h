/**
*Author: zbf
*Date: 2021/01/14
*Desc:
*/
#ifndef __GSTONE_SECURITY_TYPES_H
#define __GSTONE_SECURITY_TYPES_H

#include <string.h>
#include <string>
#include <stdint.h>
#include "dds_base_type.h"
//#include "PITypes.h"
#include "rtps/basetypes/Guid.h"

namespace gstone
{

#ifdef USE_PLATFORM_TYPE
	//basic types;
	typedef gvoid gvoid_t;
	typedef gbool gbool_t;
	typedef gchar gchar_t;
	typedef gint8 gint8_t;
	typedef guint8 guint8_t;
	typedef gint16 gint16_t;
	typedef guint16 guint16_t;
	typedef gint32 gint32_t;
	typedef guint32 guint32_t;
	typedef gint64 gint64_t;
	typedef guint64 guint64_t;
	typedef gstring gstring_t;
#else
	typedef void gvoid_t;
	typedef bool gbool_t;
	typedef char gchar_t;
	typedef int8_t gint8_t;
	typedef uint8_t guint8_t;
	typedef int16_t gint16_t;
	typedef uint16_t guint16_t;
	typedef int32_t gint32_t;
	typedef uint32_t guint32_t;
	typedef int64_t gint64_t;
	typedef uint64_t guint64_t;
	typedef std::string gstring_t;

#endif

#ifndef OCTET4_TYPE

	typedef guint8_t goctet4_t[4];

	typedef guint8_t sec_octet_t;

#endif

	typedef DDS::DomainId_t DomainId_t;

	static gstone::core::GUID SECURITY_GUID_UNKNOWN = GUID_UNKNOWN;

	typedef struct SecureMessage
	{
		sec_octet_t* buffer;
		guint32_t length;
		guint32_t max_size;
	} SecureMessage_t;

	//dataholder,temporary
	//typedef gstone::gint32_t SecDataHolderSeq;

	//define the security's type,independly
	typedef gstone::gvoid_t gvoid_t;
	typedef gstone::gbool_t gbool_t;
	typedef gstone::gchar_t gchar_t;
	typedef gstone::gint8_t gint8_t;
	typedef gstone::guint8_t guint8_t;
	typedef gstone::gint16_t gint16_t;
	typedef gstone::guint16_t guint16_t;
	typedef gstone::gint32_t gint32_t;
	typedef gstone::guint32_t guint32_t;
	typedef gstone::gint64_t gint64_t;
	typedef gstone::guint64_t guint64_t;
	typedef gstone::gstring_t gstring_t;

}

#endif /*__GSTONE_SECURITY_TYPES_H*/

