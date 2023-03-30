/**
*Author: zbf
*Date: 2020/12/23
*Desc: 
*/
#ifndef __GSTONE_SERIALIZEDPAYLOAD_API_H
#define __GSTONE_SERIALIZEDPAYLOAD_API_H

#include <memory>

#include "basetypes/OsTypes.h"
#include "gs_dds_def.h"

#define PAYLOADMINLEN 0

__GS_DDS4CPP_BEGIN_DECLS

typedef class GS_DDS4CPP_API SerializedPayload 
{
public:
	UINT32_T length;
	octet* value;
	bool needFreeMem = true;
	bool isZeroCopyPtr = false;
public:
	SerializedPayload(bool freeMem = true);

	SerializedPayload(UINT32_T length, octet* value);

	SerializedPayload(octet *value, bool zeroCopyPtr = true);

	SerializedPayload(const SerializedPayload& sp);

	SerializedPayload& operator=(const SerializedPayload& sp);

	~SerializedPayload();

}SerializedPayload_t;

__GS_DDS4CPP_END_DECLS

#endif /*__GSTONE_SERIALIZEDPAYLOAD_API_H*/
