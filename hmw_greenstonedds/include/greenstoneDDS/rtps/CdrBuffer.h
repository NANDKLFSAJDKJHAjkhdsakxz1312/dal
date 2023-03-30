/**
*Author: zbf
*Date: 2020/12/23
*Desc: 
*/
#ifndef __GSTONE_CDRBUFFER_API_H
#define __GSTONE_CDRBUFFER_API_H

#include <string.h>
#include <sstream>
#include <cstdint>
#include <stdlib.h>
#include <map>
#include <iostream>

#include "ErrorInfo.h"
#include "gs_dds_def.h"

//1G
#define MAXMEMLEN (1024*1024*1024)
//#define MAXMEMLEN (1024*64)
__GS_DDS4CPP_BEGIN_DECLS

class GS_DDS4CPP_API CdrBuffer 
{
private:
	char* m_pBuffer;
	unsigned int m_nCapture;

public:
	unsigned int m_nPos;
	unsigned int m_nLength;

private:
	CdrBuffer(const CdrBuffer& buffer) = delete;
	CdrBuffer& operator=(const CdrBuffer& buffer) = delete;

public:
	CdrBuffer();
	~CdrBuffer();
	
	uint32_t getBuf(char** buf);
	//void setBuf(void* buf, int len);
	void setBuf(void** buf, int len);
	void padding(uint32_t size);
	void jumping(uint32_t size);
	uint32_t length();
	uint32_t capture();
	void release();
	void reset();

	void setPos(uint32_t pos)
	{
		m_nPos = pos;
	}

	inline bool resize(unsigned int len)
	{
		if (len > MAXMEMLEN)
		{
			SET_LAST_ERROR_INFO(ERROR_OUT_OF_MEMORY, "not support so much memery.");
			return false;
		}

		//unsigned int memlen = 2 * len > MAXMEMLEN ? MAXMEMLEN : 2 * len;
		unsigned int memlen = len;
		if (m_nPos == 0 && m_pBuffer == nullptr)
		{
			m_pBuffer = (char*)malloc(memlen);
			m_nCapture = memlen;
			return true;
		}

		m_pBuffer = (char*)realloc(m_pBuffer, memlen);
		m_nCapture = memlen;

		return true;
	}

	template <typename T> void serialize(const T& data) 
	{
		uint32_t dataLen = sizeof data;
		if (m_nPos + dataLen > m_nCapture)
		{
			resize(m_nPos + dataLen);
		}
		memcpy(m_pBuffer + m_nPos, &data, dataLen);
		m_nPos += dataLen;
		m_nLength += dataLen;
	}

	template<typename VALUE, typename LEN> void serialize(const VALUE * value, const LEN len) 
	{
		uint32_t dataLen = sizeof(VALUE) * len;
		if (m_nPos + dataLen > m_nCapture)
		{
			resize(m_nPos + dataLen);
		}
		memcpy(m_pBuffer + m_nPos, value, dataLen);
		m_nPos += dataLen;
		m_nLength += dataLen;
	}

	template<typename T> void deserialize(T& data) 
	{
		uint32_t dataLen = sizeof data;
		if (m_nPos + dataLen > m_nLength)
		{
			char szError[1024] = { 0 };
			snprintf(szError, sizeof szError, "deserialize error. m_nPos:%d, dataLen: %d, ,m_nLength:%d"
				, m_nPos, dataLen, m_nLength);
			SET_LAST_ERROR_INFO(ERROR_DESERIALIZE_OUTOFBUFLEN, szError);
			return;
		}
		memcpy(&data, m_pBuffer + m_nPos, dataLen);
		m_nPos += dataLen;
	}

	template<typename VALUE, typename LEN> void deserialize(VALUE * value, const LEN len) 
	{
		uint32_t dataLen = len * sizeof(VALUE);
		if (m_nPos + dataLen > m_nLength)
		{
			char szError[1024] = { 0 };
			snprintf(szError, sizeof szError, "deserialize error. m_nPos:%d, dataLen: %d, ,m_nLength:%d"
				, m_nPos, dataLen, m_nLength);
			SET_LAST_ERROR_INFO(ERROR_DESERIALIZE_OUTOFBUFLEN, szError);
			return;
		}
		memcpy(value, m_pBuffer + m_nPos, dataLen);
		m_nPos += dataLen;
	}
};

__GS_DDS4CPP_END_DECLS

#endif /*__GSTONE_CDRBUFFER_API_H*/
