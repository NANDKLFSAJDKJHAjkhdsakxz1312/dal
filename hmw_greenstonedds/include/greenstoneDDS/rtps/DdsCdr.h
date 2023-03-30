/**
*Author: zbf
*Date: 2020/12/23
*Desc: 
*/
#ifndef __GSTONE_DDSCDR_API_H
#define __GSTONE_DDSCDR_API_H

#include <vector>
#include <map>
#include <stdint.h>
#include "CdrState.h"
#include "CdrBuffer.h"
#include "SerializedPayloadHeader.h"
#include "gs_dds_def.h"
#include <type_traits>
#include "PITypes.h"

__GS_DDS4CPP_BEGIN_DECLS

class GS_DDS4CPP_API DdsCdr 
{
public:
	DdsCdr();
	~DdsCdr();

private:
	DdsCdr(const DdsCdr&) = delete;
	DdsCdr& operator=(const DdsCdr&) = delete;

private:
	void* cdr;

private:
	bool id2eMemHeader(unsigned short id, uint32_t& eMemHeader);

	uint32_t calcParamLen(uint32_t len);

	CdrState& getCdrState();

	void setCdrState(const CdrState& state);

public:
	CdrBuffer& getCdrBuffer();

	//void setCdrBuffer(const CdrBuffer& buffer);

private:
	bool readPidAndSize();

	void resetPidAndSize();

	bool id2pid(bool flagi, bool flagm, unsigned short id, unsigned short& pid);

	unsigned short pid2id(unsigned short pid);

	int32_t getPid();

	int32_t getBufferSize();

public:
	void init(const SerializedPayloadHeader& spHeader, const uint32_t _init_buffer_size=0);

	int getBuf(void** buf);

	//void setBuf(void* buf, int len);

	void setBuf(void** buf, int len);
	//for ap
	void setBuf(void** buf, int len, const SerializedPayloadHeader &_header);

	void release();

	void getLastErrorInfo(int32_t& errorNo, char* errorInfo);

	int getEncoding();

	/*************************** primitive types *************************/

	bool readPidAndSizeEx(USHORT& pid, int32_t& size);

	//byte uint8
	DdsCdr& serialize(const unsigned char data);
	DdsCdr& deserialize(unsigned char& data);

	DdsCdr& serialize(const unsigned char data, const unsigned short id);
	DdsCdr& deserialize(unsigned char& data, const unsigned short id);

	DdsCdr& serialize(const bool data);
	DdsCdr& deserialize(bool& data);

	DdsCdr& serialize(const bool data, const unsigned short id);
	DdsCdr& deserialize(bool& data, const unsigned short id);

	//char8 int8
	DdsCdr& serialize(const char data);
	DdsCdr& deserialize(char& data);

	DdsCdr& serialize(const char data, const unsigned short id);
	DdsCdr& deserialize(char& data, const unsigned short id);

	DdsCdr& serialize(const char16_t data);
	DdsCdr& deserialize(char16_t& data);

	DdsCdr& serialize(const char16_t data, const unsigned short id);
	DdsCdr& deserialize(char16_t& data, const unsigned short id);

	DdsCdr& serialize(const short data);
	DdsCdr& deserialize(short& data);

	DdsCdr& serialize(const short data, const unsigned short id);
	DdsCdr& deserialize(short& data, const unsigned short id);

	DdsCdr& serialize(const unsigned short data);
	DdsCdr& deserialize(unsigned short& data);

	DdsCdr& serialize(const unsigned short data, const unsigned short id);
	DdsCdr& deserialize(unsigned short& data, const unsigned short id);

	DdsCdr& serialize(const int32_t data);
	DdsCdr& deserialize(int32_t& data);

	DdsCdr& serialize(const int32_t data, const unsigned short id);
	DdsCdr& deserialize(int32_t& data, const unsigned short id);

	DdsCdr& serialize(const uint32_t data);
	DdsCdr& deserialize(uint32_t& data);

	DdsCdr& serialize(const uint32_t data, const unsigned short id);
	DdsCdr& deserialize(uint32_t& data, const unsigned short id);

	DdsCdr& serialize(const int64_t data);
	DdsCdr& deserialize(int64_t& data);

	DdsCdr& serialize(const int64_t data, const unsigned short id);
	DdsCdr& deserialize(int64_t& data, const unsigned short id);

	DdsCdr& serialize(const uint64_t data);
	DdsCdr& deserialize(uint64_t& data);

	DdsCdr& serialize(const uint64_t data, const unsigned short id);
	DdsCdr& deserialize(uint64_t& data, const unsigned short id);

	//float32
	DdsCdr& serialize(const float data);
	DdsCdr& deserialize(float& data);

	DdsCdr& serialize(const float data, const unsigned short id);
	DdsCdr& deserialize(float& data, const unsigned short id);

	//float64
	DdsCdr& serialize(const double data);
	DdsCdr& deserialize(double& data);

	DdsCdr& serialize(const double data, const unsigned short id);
	DdsCdr& deserialize(double& data, const unsigned short id);

	//float128
	DdsCdr& serialize(const long double data);
	DdsCdr& deserialize(long double& data);

	DdsCdr& serialize(const long double data, const unsigned short id);
	DdsCdr& deserialize(long double& data, const unsigned short id);

	//include nul
	DdsCdr& serialize(const std::string& data);
	DdsCdr& deserialize(std::string& data);

	DdsCdr& serialize(const std::string& data, const unsigned short id);
	DdsCdr& deserialize(std::string& data, const unsigned short id);

	DdsCdr& serialize(const std::u16string& data);
	DdsCdr& deserialize(std::u16string& data);

	DdsCdr& serialize(const std::u16string& data, const unsigned short id);
	DdsCdr& deserialize(std::u16string& data, const unsigned short id);

	/*************************** array types *************************/
	DdsCdr& serialize(const unsigned char* data, uint32_t size);
	DdsCdr& deserialize(unsigned char* data, uint32_t& size);

	DdsCdr& serialize(const unsigned char* data, uint32_t size, const unsigned short id);
	DdsCdr& deserialize(unsigned char* data, uint32_t& size, const unsigned short id);

	DdsCdr& serialize(const bool* data, uint32_t size);
	DdsCdr& deserialize(bool* data, uint32_t& size);

	DdsCdr& serialize(const bool* data, uint32_t size, const unsigned short id);
	DdsCdr& deserialize(bool* data, uint32_t& size, const unsigned short id);

	DdsCdr& serialize(const char* data, uint32_t size);
	DdsCdr& deserialize(char* data, uint32_t& size);

	DdsCdr& serialize(const char* data, uint32_t size, const unsigned short id);
	DdsCdr& deserialize(char* data, uint32_t& size, const unsigned short id);

	DdsCdr& serialize(const char16_t* data, uint32_t size);
	DdsCdr& deserialize(char16_t* data, uint32_t& size);

	DdsCdr& serialize(const char16_t* data, uint32_t size, const unsigned short id);
	DdsCdr& deserialize(char16_t* data, uint32_t& size, const unsigned short id);

	DdsCdr& serialize(const short* data, uint32_t size);
	DdsCdr& deserialize(short* data, uint32_t& size);

	DdsCdr& serialize(const short* data, uint32_t size, const unsigned short id);
	DdsCdr& deserialize(short* data, uint32_t& size, const unsigned short id);

	DdsCdr& serialize(const unsigned short* data, uint32_t size);
	DdsCdr& deserialize(unsigned short* data, uint32_t& size);

	DdsCdr& serialize(const unsigned short* data, uint32_t size, const unsigned short id);
	DdsCdr& deserialize(unsigned short* data, uint32_t& size, const unsigned short id);

	DdsCdr& serialize(const int32_t* data, uint32_t size);
	DdsCdr& deserialize(int32_t* data, uint32_t& size);

	DdsCdr& serialize(const int32_t* data, uint32_t size, const unsigned short id);
	DdsCdr& deserialize(int32_t* data, uint32_t& size, const unsigned short id);

	DdsCdr& serialize(const uint32_t* data, uint32_t size);
	DdsCdr& deserialize(uint32_t* data, uint32_t& size);

	DdsCdr& serialize(const uint32_t* data, uint32_t size, const unsigned short id);
	DdsCdr& deserialize(uint32_t* data, uint32_t& size, const unsigned short id);

	DdsCdr& serialize(const int64_t* data, uint32_t size);
	DdsCdr& deserialize(int64_t* data, uint32_t& size);

	DdsCdr& serialize(const int64_t* data, uint32_t size, const unsigned short id);
	DdsCdr& deserialize(int64_t* data, uint32_t& size, const unsigned short id);

	DdsCdr& serialize(const uint64_t* data, uint32_t size);
	DdsCdr& deserialize(uint64_t* data, uint32_t& size);

	DdsCdr& serialize(const uint64_t* data, uint32_t size, const unsigned short id);
	DdsCdr& deserialize(uint64_t* data, uint32_t& size, const unsigned short id);

	DdsCdr& serialize(const float* data, uint32_t size);
	DdsCdr& deserialize(float* data, uint32_t& size);

	DdsCdr& serialize(const float* data, uint32_t size, const unsigned short id);
	DdsCdr& deserialize(float* data, uint32_t& size, const unsigned short id);

	DdsCdr& serialize(const double* data, uint32_t size);
	DdsCdr& deserialize(double* data, uint32_t& size);

	DdsCdr& serialize(const double* data, uint32_t size, const unsigned short id);
	DdsCdr& deserialize(double* data, uint32_t& size, const unsigned short id);

	DdsCdr& serialize(const long double* data, uint32_t size);
	DdsCdr& deserialize(long double* data, uint32_t& size);

	DdsCdr& serialize(const long double* data, uint32_t size, const unsigned short id);
	DdsCdr& deserialize(long double* data, uint32_t& size, const unsigned short id);

	DdsCdr& serialize(const std::string* data, uint32_t size);
	DdsCdr& deserialize(std::string* data, uint32_t& size);

	DdsCdr& serialize(const std::string* data, uint32_t size, const unsigned short id);
	DdsCdr& deserialize(std::string* data, uint32_t& size, const unsigned short id);

	DdsCdr& serialize(const std::u16string* data, uint32_t size);
	DdsCdr& deserialize(std::u16string* data, uint32_t& size);

	DdsCdr& serialize(const std::u16string* data, uint32_t size, const unsigned short id);
	DdsCdr& deserialize(std::u16string* data, uint32_t& size, const unsigned short id);

	/*************************** vector types *************************/
	DdsCdr& serialize(const std::vector<unsigned char>& data);
	DdsCdr& deserialize(std::vector<unsigned char>& data);

	DdsCdr& serialize(const std::vector<unsigned char>& data, const unsigned short id);
	DdsCdr& deserialize(std::vector<unsigned char>& data, const unsigned short id);

	DdsCdr& serialize(const std::vector<bool>& data);
	DdsCdr& deserialize(std::vector<bool>& data);

	DdsCdr& serialize(const std::vector<bool>& data, const unsigned short id);
	DdsCdr& deserialize(std::vector<bool>& data, const unsigned short id);

	DdsCdr& serialize(const std::vector<char>& data);
	DdsCdr& deserialize(std::vector<char>& data);

	DdsCdr& serialize(const std::vector<char>& data, const unsigned short id);
	DdsCdr& deserialize(std::vector<char>& data, const unsigned short id);

	DdsCdr& serialize(const std::vector<char16_t>& data);
	DdsCdr& deserialize(std::vector<char16_t>& data);

	DdsCdr& serialize(const std::vector<char16_t>& data, const unsigned short id);
	DdsCdr& deserialize(std::vector<char16_t>& data, const unsigned short id);

	DdsCdr& serialize(const std::vector<short>& data);
	DdsCdr& deserialize(std::vector<short>& data);

	DdsCdr& serialize(const std::vector<short>& data, const unsigned short id);
	DdsCdr& deserialize(std::vector<short>& data, const unsigned short id);

	DdsCdr& serialize(const std::vector<unsigned short>& data);
	DdsCdr& deserialize(std::vector<unsigned short>& data);

	DdsCdr& serialize(const std::vector<unsigned short>& data, const unsigned short id);
	DdsCdr& deserialize(std::vector<unsigned short>& data, const unsigned short id);

	DdsCdr& serialize(const std::vector<int32_t>& data);
	DdsCdr& deserialize(std::vector<int32_t>& data);

	DdsCdr& serialize(const std::vector<int32_t>& data, const unsigned short id);
	DdsCdr& deserialize(std::vector<int32_t>& data, const unsigned short id);

	DdsCdr& serialize(const std::vector<uint32_t>& data);
	DdsCdr& deserialize(std::vector<uint32_t>& data);

	DdsCdr& serialize(const std::vector<uint32_t>& data, const unsigned short id);
	DdsCdr& deserialize(std::vector<uint32_t>& data, const unsigned short id);

	DdsCdr& serialize(const std::vector<int64_t>& data);
	DdsCdr& deserialize(std::vector<int64_t>& data);

	DdsCdr& serialize(const std::vector<int64_t>& data, const unsigned short id);
	DdsCdr& deserialize(std::vector<int64_t>& data, const unsigned short id);

	DdsCdr& serialize(const std::vector<uint64_t>& data);
	DdsCdr& deserialize(std::vector<uint64_t>& data);

	DdsCdr& serialize(const std::vector<uint64_t>& data, const unsigned short id);
	DdsCdr& deserialize(std::vector<uint64_t>& data, const unsigned short id);

	DdsCdr& serialize(const std::vector<float>& data);
	DdsCdr& deserialize(std::vector<float>& data);

	DdsCdr& serialize(const std::vector<float>& data, const unsigned short id);
	DdsCdr& deserialize(std::vector<float>& data, const unsigned short id);

	DdsCdr& serialize(const std::vector<double>& data);
	DdsCdr& deserialize(std::vector<double>& data);

	DdsCdr& serialize(const std::vector<double>& data, const unsigned short id);
	DdsCdr& deserialize(std::vector<double>& data, const unsigned short id);

	DdsCdr& serialize(const std::vector<long double>& data);
	DdsCdr& deserialize(std::vector<long double>& data);

	DdsCdr& serialize(const std::vector<long double>& data, const unsigned short id);
	DdsCdr& deserialize(std::vector<long double>& data, const unsigned short id);

	DdsCdr& serialize(const std::vector<std::string>& data);
	DdsCdr& deserialize(std::vector<std::string>& data);

	DdsCdr& serialize(const std::vector<std::string>& data, const unsigned short id);
	DdsCdr& deserialize(std::vector<std::string>& data, const unsigned short id);

	DdsCdr& serialize(const std::vector<std::u16string>& data);
	DdsCdr& deserialize(std::vector<std::u16string>& data);

	DdsCdr& serialize(const std::vector<std::u16string>& data, const unsigned short id);
	DdsCdr& deserialize(std::vector<std::u16string>& data, const unsigned short id);

	/************************** template achieve *************************/
	//add for enum
	template<typename _T>
	inline DdsCdr &serialize_aux(const _T &_data, std::true_type)
	{
		uint32_t temp = static_cast<uint32_t>(_data);
		serialize(temp);
		return *this;
	}

	template<typename _T>
	inline DdsCdr &serialize_aux(const _T &_data, std::false_type)
	{
		_data.serialize(*this);
		return *this;
	}

	template<class _T_>
	inline DdsCdr& serialize(const _T_& data)
	{
		return serialize_aux(data, std::is_enum<_T_>());
	}

 	template<class _T_>
	inline DdsCdr& serialize(const _T_& data, const unsigned short id)
	{
		if (getCdrState().encoding != PLCDR_ENCODING)
		{
			SET_LAST_ERROR_INFO(ERROR_ENCODING_ERROR, "serialize failed. encoding error");
			return *this;
		}
		CdrState tmpCdrState = getCdrState();

		int32_t startOffset = getCdrState().offset;
		serialize(data);//data.serialize(*this);
		int32_t endOffset = getCdrState().offset;
		uint32_t len = endOffset - startOffset;
		uint32_t tmpLen = calcParamLen(len);

		setCdrState(tmpCdrState);
		//m_stBuffer.m_nLength -= len;
		//m_stBuffer.m_nPos -= len;
		getCdrBuffer().m_nLength -= len;
		getCdrBuffer().m_nPos -= len;

		if (tmpLen > 0xffff)
		{
			uint32_t eMemHeader = 0;
			if (id2eMemHeader(id, eMemHeader))
			{
				unsigned short pid = PID_EXTENDED | PID_FLAG_M;
				serialize(pid);
				serialize(static_cast<USHORT>(PID_EXTENDED_LEN));
				serialize(eMemHeader);
				serialize(tmpLen);
				serialize(data);//data.serialize(*this);
				//m_stBuffer.padding(tmpLen - len);
				//m_stState.offset += tmpLen - len;

				getCdrBuffer().padding(tmpLen - len);
				getCdrState().offset += tmpLen - len;
			}
			else
			{
				char szError[1024] = { 0 };
				snprintf(szError, sizeof szError, "id2eMemHeader failed. id: %d", id);
				SET_LAST_ERROR_INFO(ERROR_SERIALIZE_ID2EMEMBERHEADER_FAILED, szError);
			}
		}
		else
		{
			USHORT pid = 0;
			if (id2pid(false, false, id, pid))
			{
				serialize(pid);
				serialize(static_cast<USHORT>(tmpLen));
				serialize(data);//data.serialize(*this);
				//m_stBuffer.padding(tmpLen - len);
				//m_stState.offset += tmpLen - len;

				getCdrBuffer().padding(tmpLen - len);
				getCdrState().offset += tmpLen - len;
			}
			else
			{
				char szError[1024] = { 0 };
				snprintf(szError, sizeof szError, "id2pid failed. id: %d", id);
				SET_LAST_ERROR_INFO(ERROR_SERIALIZE_ID2PID_FAILED, szError);
			}
		}

		return *this;
	}

	template<typename _T>
	inline DdsCdr &deserialize_aux(_T &_data, std::true_type)
	{
		uint32_t temp = 0;
		deserialize(temp);
		_data = static_cast<_T>(temp);
		return *this;
	}

	template<typename _T>
	inline DdsCdr &deserialize_aux(_T &_data, std::false_type)
	{
		_data.deserialize(*this);
		return *this;
	}

	template<typename _T_>
	inline DdsCdr& deserialize(_T_& _data)
	{
		return deserialize_aux(_data, std::is_enum<_T_>());
	}

	template<typename _T_>
	inline DdsCdr& deserialize(_T_& data, uint32_t data_len, const unsigned short id)
	{
		if (!readPidAndSize())
			return *this;

		if (getPid() != id)
		{
			char szError[1024] = { 0 };
			snprintf(szError, sizeof szError, "warning, id = %d is not existed.", id);
			SET_LAST_ERROR_INFO(ERROR_DESERIALIZE_FAILED, szError);
			return *this;
		}

		resetPidAndSize();
		//should confirm from upperlayer.
		/* todo : need jumping pad ???? */
		data.deserialize(*this, data_len);

		resetPidAndSize();
		return *this;
	}

	template<typename _T_>
	inline DdsCdr& deserialize(_T_& data, const unsigned short id)
	{
		if (!readPidAndSize())
			return *this;

		if (getPid() != id)
		{
			char szError[1024] = { 0 };
			snprintf(szError, sizeof szError, "warning, id = %d is not existed.", id);
			SET_LAST_ERROR_INFO(ERROR_DESERIALIZE_FAILED, szError);
			return *this;
		}

		resetPidAndSize();

		int32_t startOffset = getCdrState().offset;
		deserialize(data);//data.deserialize(*this);
		int32_t endOffset = getCdrState().offset;
		uint32_t len = endOffset - startOffset;
		uint32_t padsize = calcParamLen(len) - len;
		/* jump pad */
		getCdrBuffer().jumping(padsize);
		getCdrState().offset += padsize;

		resetPidAndSize();
		return *this;
	}

	template<typename _T_>
	inline DdsCdr& serialize(const std::vector<_T_>& data)
	{
		serialize(static_cast<uint32_t>(data.size()));
		for (int i = 0; i < data.size(); i++)
		{
			//data[i].serialize(*this);
			this->serialize(data[i]);
		}
		return *this;
	}

	template<typename _T_>
	inline DdsCdr& serialize(const std::vector<_T_>& data, const unsigned short id)
	{
		if (getCdrState().encoding != PLCDR_ENCODING)
		{
			SET_LAST_ERROR_INFO(ERROR_ENCODING_ERROR, "serialize failed. encoding error");
			return *this;
		}
		//todo optimize
		//CdrState tmpCdrState = m_stState;
		CdrState tmpCdrState = getCdrState();

		int32_t startOffset = getCdrState().offset;
		serialize(data);
		int32_t endOffset = getCdrState().offset;
		uint32_t len = endOffset - startOffset;
		uint32_t tmpLen = calcParamLen(len);

		setCdrState(tmpCdrState);
		//m_stBuffer.m_nLength -= len;
		//m_stBuffer.m_nPos -= len;

		getCdrBuffer().m_nLength -= len;
		getCdrBuffer().m_nPos -= len;
		// end todo optimize

		if (tmpLen > 0xffff)
		{
			uint32_t eMemHeader = 0;
			if (id2eMemHeader(id, eMemHeader))
			{
				unsigned short pid = PID_EXTENDED | PID_FLAG_M;
				serialize(pid);
				serialize(static_cast<USHORT>(PID_EXTENDED_LEN));
				serialize(eMemHeader);
				serialize(tmpLen);
				serialize(data);
				//m_stBuffer.padding(tmpLen - len);
				//m_stState.offset += tmpLen - len;
				getCdrBuffer().padding(tmpLen - len);
				getCdrState().offset += tmpLen - len;
			}
			else
			{
				char szError[1024] = { 0 };
				snprintf(szError, sizeof szError, "id2eMemHeader failed. id: %d", id);
				SET_LAST_ERROR_INFO(ERROR_SERIALIZE_ID2EMEMBERHEADER_FAILED, szError);
			}
		}
		else
		{
			USHORT pid = 0;
			if (id2pid(false, false, id, pid))
			{
				serialize(pid);
				serialize(static_cast<USHORT>(tmpLen));
				serialize(data);
				//m_stBuffer.padding(tmpLen - len);
				//m_stState.offset += tmpLen - len;
				getCdrBuffer().padding(tmpLen - len);
				getCdrState().offset += tmpLen - len;
			}
			else
			{
				char szError[1024] = { 0 };
				snprintf(szError, sizeof szError, "id2pid failed. id: %d", id);
				SET_LAST_ERROR_INFO(ERROR_SERIALIZE_ID2PID_FAILED, szError);
			}
		}
		return *this;
	}

	template<typename _T_>
	inline DdsCdr& deserialize(std::vector<_T_>& data)
	{
		uint32_t size = 0;
		deserialize(size);

		data.resize(size);
		for (int i = 0; i < size; i++)
		{
			//data[i].deserialize(*this);
			this->deserialize(data[i]);
		}
		return *this;
	}

	template<typename _T_>
	inline DdsCdr& deserialize(std::vector<_T_>& data, const unsigned short id)
	{
		if (!readPidAndSize())
			return *this;

		if (getPid() != id)
		{
			char szError[1024] = { 0 };
			snprintf(szError, sizeof szError, "warning, id = %d is not existed.", id);
			SET_LAST_ERROR_INFO(ERROR_DESERIALIZE_FAILED, szError);
			return *this;
		}
		//uint32_t bufSize = m_nBufSize;
		uint32_t bufSize = getBufferSize();

		resetPidAndSize();
		//uint32_t start = m_stState.offset;
		uint32_t start = getCdrState().offset;
		deserialize(data);
		//uint32_t end = m_stState.offset;
		uint32_t end = getCdrState().offset;
		resetPidAndSize();

		//m_stBuffer.jumping(bufSize - (end - start));
		getCdrBuffer().jumping(bufSize - (end - start));
		//m_stState.offset += bufSize - (end - start);
		getCdrState().offset += bufSize - (end - start);
		return *this;
	}

	template<typename _DATA_, size_t _SIZE_>
	inline DdsCdr& serialize(const std::array<_DATA_, _SIZE_>& data)
	{
		//return serialize(data.data(), static_cast<uint32_t>(data.size()));
		for(unsigned int i=0;i<_SIZE_;i++)
		{
			this->serialize(data[i]);
		}
		return *this;
	}

	template<typename _DATA_, size_t _SIZE_>
	inline DdsCdr& serialize(const std::array<_DATA_, _SIZE_>& data, const unsigned short id)
	{
		return serialize(data.data(), static_cast<uint32_t>(data.size()), id);
	}

	template<typename _DATA_, size_t _SIZE_>
	inline DdsCdr& deserialize(std::array<_DATA_, _SIZE_>& data)
	{
		uint32_t len = data.size();
		//deserialize(data.data(), len);
		for(unsigned int i=0;i<_SIZE_;i++)
		{
			this->deserialize(data[i]);
		}
		return *this;
	}

	template<typename _DATA_, size_t _SIZE_>
	inline DdsCdr& deserialize(std::array<_DATA_, _SIZE_>& data, unsigned short id)
	{
		uint32_t len = data.size();
		return deserialize(data.data(), len, id);
	}

	template<typename _DATA_, typename _SIZE_>
	inline DdsCdr& serialize(_DATA_* data, _SIZE_ size)
	{
		return serialize(data, static_cast<uint32_t>(size));
	}

	template<typename _DATA_, typename _SIZE_>
	inline DdsCdr& serialize(_DATA_* data, _SIZE_ size, const unsigned short id)
	{
		if (getCdrState().encoding != PLCDR_ENCODING)
		{
			SET_LAST_ERROR_INFO(ERROR_ENCODING_ERROR, "serialize failed. encoding error");
			return *this;
		}
		CdrState tmpCdrState = getCdrState();

		int32_t startOffset = getCdrState().offset;
		for (int i = 0; i < int(size); i++)
		{
			serialize(*(data + i));
			//serialize(*(data + i), id);
		}
		int32_t endOffset = getCdrState().offset;
		uint32_t len = endOffset - startOffset;
		uint32_t tmpLen = calcParamLen(len);

		//m_stState = tmpCdrState;
		setCdrState(tmpCdrState);
		getCdrBuffer().m_nLength -= len;
		getCdrBuffer().m_nPos -= len;

		if (tmpLen > 0xffff)
		{
			uint32_t eMemHeader = 0;
			if (id2eMemHeader(id, eMemHeader))
			{
				unsigned short pid = PID_EXTENDED | PID_FLAG_M;
				serialize(pid);
				serialize(static_cast<USHORT>(PID_EXTENDED_LEN));
				serialize(eMemHeader);
				serialize(tmpLen);
				for (int i = 0; i < int(size); i++)
				{
					//todo serialize id, len
					serialize(*(data + i));
					//serialize(*(data + i), id);
				}
				getCdrBuffer().padding(tmpLen - len);
				getCdrState().offset += tmpLen - len;
			}
			else
			{
				char szError[1024] = { 0 };
				snprintf(szError, sizeof szError, "id2eMemHeader failed. id: %d", id);
				SET_LAST_ERROR_INFO(ERROR_SERIALIZE_ID2EMEMBERHEADER_FAILED, szError);
			}
		}
		else
		{
			USHORT pid = 0;
			if (id2pid(false, false, id, pid))
			{
				serialize(pid);
				serialize(static_cast<USHORT>(tmpLen));
				for (int i = 0; i < int(size); i++)
				{
					//todo serialize id, len
					serialize(*(data + i));
					//serialize(*(data + i), id);
				}
				getCdrBuffer().padding(tmpLen - len);
				getCdrState().offset += tmpLen - len;
			}
			else
			{
				char szError[1024] = { 0 };
				snprintf(szError, sizeof szError, "id2pid failed. id: %d", id);
				SET_LAST_ERROR_INFO(ERROR_SERIALIZE_ID2PID_FAILED, szError);
			}
		}

		return *this;
	}

	template<typename _DATA_, typename _SIZE_>
	inline DdsCdr& deserialize(_DATA_* data, _SIZE_ size)
	{
		uint32_t len = size;
		deserialize(data, len);
		return *this;
	}

	template<typename _DATA_, typename _SIZE_>
	inline DdsCdr& deserialize(_DATA_* data, _SIZE_ size, const unsigned short id)
	{
		if (!readPidAndSize())
			return *this;

		/*
		if (getPid() != id)
		{
			char szError[1024] = { 0 };
			snprintf(szError, sizeof szError, "warning, id = %d is not existed.", id);
			SET_LAST_ERROR_INFO(ERROR_DESERIALIZE_FAILED, szError);
			return *this;
		}
		*/

		resetPidAndSize();
		for (int i = 0; i < size; i++)
		{
			//if (!readPidAndSize())
			//	return *this;
			//(data + i)->deserialize(*this, getBufferSize());
			(data + i)->deserialize(*this);
			//resetPidAndSize();
		}
		resetPidAndSize();

		return *this;
	}

	template<typename _KEY_, typename _VALUE_>
	inline DdsCdr& serialize(const std::map<_KEY_, _VALUE_>& data)
	{
		uint32_t len = data.size();
		serialize(len);

		for (auto it = data.begin(); it != data.end(); ++it)
		{
			serialize(it->first);
			serialize(it->second);
		}
		return *this;
	}

	template<typename _KEY_, typename _VALUE_>
	inline DdsCdr& deserialize(std::map<_KEY_, _VALUE_>& data)
	{
		uint32_t len = 0;
		deserialize(len);

		for (uint32_t i = 0; i < len; i++)
		{
			_KEY_ key;
			_VALUE_ value;
			deserialize(key);
			deserialize(value);
			data.insert(std::pair<_KEY_, _VALUE_>(key, value));
		}
		return *this;
	}

	template<typename _KEY_, typename _VALUE_>
	inline DdsCdr& serialize(const std::map<_KEY_, _VALUE_>& data, const unsigned short id)
	{
		if (getCdrState().encoding != PLCDR_ENCODING)
		{
			SET_LAST_ERROR_INFO(ERROR_ENCODING_ERROR, "serialize failed. encoding error");
			return *this;
		}
		//todo optimize
		//CdrState tmpCdrState = m_stState;
		CdrState tmpCdrState = getCdrState();

		int32_t startOffset = getCdrState().offset;
		serialize(data);
		int32_t endOffset = getCdrState().offset;
		uint32_t len = endOffset - startOffset;
		uint32_t tmpLen = calcParamLen(len);

		//m_stState = tmpCdrState;
		setCdrState(tmpCdrState);
		//m_stBuffer.m_nLength -= len;
		getCdrBuffer().m_nLength -= len;
		getCdrBuffer().m_nPos -= len;
		// end todo optimize

		if (tmpLen > 0xffff)
		{
			uint32_t eMemHeader = 0;
			if (id2eMemHeader(id, eMemHeader))
			{
				unsigned short pid = PID_EXTENDED | PID_FLAG_M;
				serialize(pid);
				serialize(static_cast<USHORT>(PID_EXTENDED_LEN));
				serialize(eMemHeader);
				serialize(tmpLen);
				serialize(data);
				getCdrBuffer().padding(tmpLen - len);
				getCdrState().offset += tmpLen - len;
			}
			else
			{
				char szError[1024] = { 0 };
				snprintf(szError, sizeof szError, "id2eMemHeader failed. id: %d", id);
				SET_LAST_ERROR_INFO(ERROR_SERIALIZE_ID2EMEMBERHEADER_FAILED, szError);
			}
		}
		else
		{
			USHORT pid = 0;
			if (id2pid(false, false, id, pid))
			{
				serialize(pid);
				serialize(static_cast<USHORT>(tmpLen));
				serialize(data);
				getCdrBuffer().padding(tmpLen - len);
				getCdrState().offset += tmpLen - len;
			}
			else
			{
				char szError[1024] = { 0 };
				snprintf(szError, sizeof szError, "id2pid failed. id: %d", id);
				SET_LAST_ERROR_INFO(ERROR_SERIALIZE_ID2PID_FAILED, szError);
			}
		}
	}

	template<typename _KEY_, typename _VALUE_>
	inline DdsCdr& deserialize(std::map<_KEY_, _VALUE_>& data, const unsigned short id)
	{
		if (!readPidAndSize())
			return *this;

		if (getPid() != id)
		{
			char szError[1024] = { 0 };
			snprintf(szError, sizeof szError, "warning, id = %d is not existed.", id);
			SET_LAST_ERROR_INFO(ERROR_DESERIALIZE_FAILED, szError);
			return *this;
		}

		uint32_t bufSize = getBufferSize();
		resetPidAndSize();

		uint32_t start = getCdrState().offset;
		deserialize(data);
		uint32_t end = getCdrState().offset;
		getCdrBuffer().jumping(bufSize - (end - start));
		getCdrState().offset += bufSize - (end - start);

		resetPidAndSize();
		return *this;
	}
};

__GS_DDS4CPP_END_DECLS

#endif /*__GSTONE_DDSCDR_API_H*/
