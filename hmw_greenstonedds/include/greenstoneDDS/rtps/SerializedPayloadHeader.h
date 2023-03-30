/**
*Author: zbf
*Date: 2020/12/23
*Desc: 
*/
#ifndef __GSTONE_SERIALIZEDPAYLOADHEADER_API_H
#define __GSTONE_SERIALIZEDPAYLOADHEADER_API_H

#include "gs_dds_def.h"

#define CDR_BE 0x0000
#define CDR_LE 0x0001
#define PL_CDR_BE 0x0002
#define PL_CDR_LE 0x0003

#define CDR2_BE 0x0010
#define CDR2_LE 0x0011
#define PL_CDR2_BE 0x0012
#define PL_CDR2_LE 0x0013

#define D_CDR_BE 0x0014
#define D_CDR_LE 0x0015

#define XML 0x0004

#define PID_EXTENDED 0x3F01
#define PID_LIST_END 0x3F02
#define PID_IGNORE 0x3F03
#define PID_OMG_REVERSED_BEGIN 0x3F04
#define PID_OMG_REVERSED_END 0x3FFF
#define PID_MAX_VALUE 0xFFFF
//todo confirm
//#define PID_MAX_VALUE 0x3FFF
#define PID_FLAG_I 0x8000
#define PID_FLAG_M 0x4000
#define PID_EXTENDED_LEN 0x8

__GS_DDS4CPP_BEGIN_DECLS

typedef char octet_;
typedef octet_ RepresentationIdentifier[2];
typedef octet_ RepresentationOptions[2];

struct GS_DDS4CPP_API SerializedPayloadHeader 
{
	RepresentationIdentifier representation_identifier;
	RepresentationOptions representation_options;//zero
};

__GS_DDS4CPP_END_DECLS

#endif /*__GSTONE_SERIALIZEDPAYLOADHEADER_API_H*/
