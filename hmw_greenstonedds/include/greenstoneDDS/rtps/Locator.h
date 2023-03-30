/**
*Author: zbf
*Date: 2020/12/23
*Desc: 
*/
#ifndef __GSTONE_LOCATOR_API_H
#define __GSTONE_LOCATOR_API_H

#include <vector>
#include <cstring>
#include "basetypes/OsTypes.h"
#include "DdsCdr.h"
#include "gs_dds_def.h"
#include "LocatorKind.h"

#define LOCATOR_INVALID(locator) {locator.kind = LOCATOR_KIND_INVALID; locator.port = LOCATOR_PORT_INVALID; LOCATOR_ADDRESS_INVALID(locator.address);}
#define LOCATOR_ADDRESS_INVALID(addr)  {memset(addr, 0,16);}

constexpr size_t ADDRESS_SIZE{16};

__GS_DDS4CPP_BEGIN_DECLS

typedef class GS_DDS4CPP_API Locator
{
public:
	INT32_T kind;
	UINT32_T port;
	octet address[ADDRESS_SIZE];

public:
	Locator();

	~Locator();

	Locator(INT32_T kind, UINT32_T port, octet address[ADDRESS_SIZE]);

	Locator(const Locator& locator);

	Locator& operator=(const Locator& locator);

	GS_BOOL operator==(const Locator& locator) const;

	GS_BOOL isCompatibilityNetProtocal(int testKind);

	GS_BOOL Dot2LongIp4(const char *_src, char *_dst) const;

	GS_BOOL LongIp42Dot(const char *_src, char *_dst);

	DdsCdr& serialize(DdsCdr& cdr) const;

	DdsCdr& deserialize(DdsCdr& cdr);

	UINT32_T hashcode() const;

	GS_BOOL operator<(const Locator& other) const;

	INT32_T getKind() const;

	void setKind(INT32_T kind);

	UINT32_T getPort() const;

	void setPort(UINT32_T port);

	octet* getAddress() ;

	void setAddress(octet address[16]);

	friend GS_DDS4CPP_API std::ostream& operator<<(std::ostream& out, const Locator& locator);
}Locator_t;

namespace std
{
	template<> struct hash<Locator_t>
	{
		GS_DDS4CPP_API std::size_t operator()(const Locator_t &loc) const
		{
			return loc.hashcode();
		}
	};
}

inline std::ostream& operator<<(std::ostream& out, const Locator& locator)
{
	return out << "kind: " << locator.kind << ", addr: " << locator.address << ", port:" << locator.port;
}

typedef std::vector<Locator_t> LocatorList;
typedef LocatorList LocatorList_t;

__GS_DDS4CPP_END_DECLS

#endif /*__GSTONE_LOCATOR_API_H*/
