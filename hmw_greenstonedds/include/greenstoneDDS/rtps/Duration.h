/**
*Author: zbf
*Date: 2020/12/23
*Desc: 
*/
#ifndef __GSTONE_DURATION_API_H
#define __GSTONE_DURATION_API_H

#include "rtps/basetypes/OsTypes.h"
#include "gs_dds_def.h"

__GS_DDS4CPP_BEGIN_DECLS

typedef class GS_DDS4CPP_API Duration
{
public:
	INT32_T seconds; // units: seconds
	UINT32_T fraction; // units: one second = 4294967296 fractions

public:
	Duration() 
		: seconds(0), fraction(0)
	{
	
	}

	Duration(INT32_T seconds, UINT32_T fraction)
		: seconds(seconds), fraction(fraction)
	{
	
	}

	Duration(uint64_t ms)
	{
		setMillisecond(ms);
	}

	~Duration() 
	{
	
	}

	Duration(const Duration& d)
	{
		seconds = d.seconds;
		fraction = d.fraction;
	}

	Duration& operator=(const Duration& d)
	{
		if (this != &d)
		{
			seconds = d.seconds;
			fraction = d.fraction;
		}
		return *this;
	}

	bool operator==(const Duration& d)
	{
		return (this->seconds == d.seconds) &&
			   (this->fraction == d.fraction);
	}

	bool operator!=(const Duration& d)
	{
		return (this->seconds != d.seconds) ||
			   (this->fraction != d.fraction);
	}

	// VOID now(Duration& dur)
	// {
	// 	UINT64_T nanosec = GetSysNanosecond();
	// 	dur.seconds = nanosec / 1000000000L;
	// 	dur.fraction = (nanosec % 1000000000L) * (1L << 32L) / 1000000000L;
	// }

	//ms
	UINT64_T toMillisecond() const
	{
		return UINT64_T(seconds) * 1000L + (UINT64_T(fraction) * 1000L + 999L) / (UINT64_T(1L) << 32L);
	}

	VOID setMillisecond(uint64_t ms)
	{
		seconds = ms / 1000L;
		fraction = ((ms % 1000L) * (UINT64_T(1L) << 32L)) / 1000L ;
	}

	bool isZero() const
	{
		return (seconds == 0) && (fraction == 0);
	}

	bool isInfinite() const
	{
		return (seconds == 0x7fffffff) && (fraction == 0xffffffff);
	}

	//us
	UINT64_T toMicrosecond() const
	{
		return UINT64_T(seconds) * 1000000L + (UINT64_T(fraction) * 1000000L + 999999L)/ (UINT64_T(1L) << 32L);
	}

	//ns
	UINT64_T toNanosecond() const
	{
		return UINT64_T(seconds) * 1000000000L + (UINT64_T(fraction) * 1000000000L + 999999999) / (UINT64_T(1L) << 32L);
	}

	static Duration duration_zero()
	{
		return Duration(0,0);
	}
	
	static Duration duration_infinite()
	{
		return Duration(0x7fffffff, 0xffffffff);
	}

	inline uint64_t getNanosecond() const
	{
		return (UINT64_T(fraction) * 1000000000L + 999999999) / (UINT64_T(1L) << 32L);
	}
}Duration_t;

__GS_DDS4CPP_END_DECLS

#endif /*__GSTONE_DURATION_API_H*/
