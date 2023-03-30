/**
*Author: zbf
*Date: 2020/12/23
*Desc: 
*/
#ifndef __GSTONE_GUIDPREFIX_API_H
#define __GSTONE_GUIDPREFIX_API_H

#include <cstring>
#include "OsTypes.h"
#include <iostream>
#include "gs_dds_def.h"

__GS_DDS4CPP_BEGIN_DECLS

//#define GUIDPREFIX_UNKNOWN {0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00}
typedef struct GS_DDS4CPP_API GuidPrefix 
{
	octet value[12];

	GuidPrefix() 
	{
		memset(value, 0, sizeof value);
	}

	~GuidPrefix() 
	{

	}

	GuidPrefix(const GuidPrefix& guidPrefix)
	{
		memcpy(value, guidPrefix.value, sizeof value);
	}

	GuidPrefix(octet value[12])
	{
		memcpy(this->value, value, sizeof this->value);
	}

	GuidPrefix(GuidPrefix&& guidPrefix)
	{
		memcpy(value, guidPrefix.value, sizeof value);
	}

	GuidPrefix& operator=(const GuidPrefix& guidPrefix)
	{
		if (this != &guidPrefix)
		{
			memcpy(value, guidPrefix.value, sizeof value);
		}
		return *this;
	}

	GuidPrefix& operator=(octet value[12])
	{
		memcpy(this->value, value, sizeof this->value);
		return *this;
	}

	GS_BOOL operator<(const GuidPrefix& guidPrefix) const
	{
		return memcmp(value, guidPrefix.value, sizeof value) < 0;
	}

	bool operator==(const GuidPrefix& guidPrefix) const
	{
		bool res = false; 
		try
		{
			res = memcmp(reinterpret_cast<const char*>(&value[0]), reinterpret_cast<const char*>(&guidPrefix.value[0]), sizeof value) == 0;
		}
		catch (const std::exception&e)
		{
			std::cout << "e.what():" << e.what() << std::endl;
		}
		return  res;
	}

	bool operator!=(const GuidPrefix& guidPrefix) const 
	{
		return memcmp(value, guidPrefix.value, sizeof value) != 0 ? true : false;
	}

	inline friend GS_DDS4CPP_API std::ostream& operator<<(std::ostream& out, const GuidPrefix& prefix);
}GuidPrefix_t;

std::ostream& operator<<(std::ostream& out, const GuidPrefix& prefix) 
{
	char value[32] = { 0 };
	for(int i = 0 ;i < 12;i++){
		sprintf(&value[2*i],"%02x",prefix.value[i]);
	};
	out << value;
	//out << reinterpret_cast<char*>(const_cast<octet*>(prefix.value));
	return out;
}

const GuidPrefix GUIDPREFIX_UNKNOWN;

__GS_DDS4CPP_END_DECLS

#endif /*__GSTONE_GUIDPREFIX_API_H*/
