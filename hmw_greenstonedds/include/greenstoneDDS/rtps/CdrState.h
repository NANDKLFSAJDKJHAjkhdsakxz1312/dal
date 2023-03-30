/**
*Author: zbf
*Date: 2020/12/23
*Desc: 
*/
#ifndef __GSTONE_CDRSTATE_API_H
#define __GSTONE_CDRSTATE_API_H

#include <cstdint>
#include "gs_dds_def.h"

__GS_DDS4CPP_BEGIN_DECLS

enum CdrEndian
{
	CDR_LITTLE_ENDIAN = 0,
	CDR_BIG_ENDIAN = 1
};

enum CdrEncoding 
{
	CDR_ENCODING = 0,
	PLCDR_ENCODING =1
};

enum CdrEversion
{
	VERSION_NONE = 0x00,
	VERSION1 = 0x01,
	VERSION2 = 0x02
};

class GS_DDS4CPP_API CdrState 
{
public:
	const CdrEndian NENDIAN;
	CdrEndian cendian;
	int32_t offset;
	int32_t origin;
	CdrEversion eversion;
	int32_t maxalign;
	CdrEncoding encoding;

public:
	CdrState();
	~CdrState();
	CdrState(const CdrState& state);
	CdrState& operator=(const CdrState& state);
	void init(CdrEndian endian, CdrEversion version, CdrEncoding encoding = CdrEncoding::CDR_ENCODING);
	int32_t getEncoding();
};

__GS_DDS4CPP_END_DECLS

#endif /*__GSTONE_CDRSTATE_API_H*/
