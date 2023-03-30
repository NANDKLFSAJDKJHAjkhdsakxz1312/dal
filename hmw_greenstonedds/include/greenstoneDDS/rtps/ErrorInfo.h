/**
*Author: zbf
*Date: 2020/12/23
*Desc: 
*/
#ifndef __GSTONE_ERRORINFO_API_H
#define __GSTONE_ERRORINFO_API_H

#include <string.h>
#include <stdio.h>
#include <stdint.h>

#include "gs_dds_def.h"

#define SET_LAST_ERROR_INFO(errorno, errorinfo) ErrorInfo::getInstance()->setLastErrorInfo(__FILE__, __LINE__, errorno, errorinfo)
#define SET_LAST_ERROR_INFO_NOLOG(errorno, errorinfo) ErrorInfo::getInstance()->setLastErrorInfo(__FILE__, __LINE__, errorno, errorinfo, false)
#define GET_LAST_ERROR_INFO(errorno, errorinfo) ErrorInfo::getInstance()->getLastErrorInfo(errorno, errorinfo)

#define NO_ERROR 0

/* general error code  [-1, -10)*/
#define ERROR_FAILED -1

#define ERROR_OUT_OF_MEMORY -2

#define ERROR_ENCODING_ERROR -3


/* serialize error code [-10, -100)*/
#define ERROR_SERIALIZE_FAILED -10

#define ERROR_SERIALIZE_ID2PID_FAILED -11

#define ERROR_SERIALIZE_ID2EMEMBERHEADER_FAILED -12

#define ERROR_PID_RESERVED_OMG -13

#define ERROR_PID_OUT_RANGE -14


/* deserialize error code [-100, -200]*/
#define ERROR_DESERIALIZE_FAILED -100

#define ERROR_DESERIALIZE_OUTOFBUFLEN -101

__GS_DDS4CPP_BEGIN_DECLS

class GS_DDS4CPP_API ErrorInfo 
{
private:
	int32_t m_nErrorNo;
	char m_szErrorInfo[1024];
	static ErrorInfo* m_pInstance;

private:
	ErrorInfo();

	ErrorInfo(const ErrorInfo& error) = delete;
	ErrorInfo& operator=(const ErrorInfo& error) = delete;

public:
	static ErrorInfo* getInstance();

	~ErrorInfo();

	void getLastErrorInfo(int32_t& errorNo, char* errorInfo);

	void setLastErrorInfo(const char* filename, uint32_t line, int32_t errorNo, const char* errorInfo, bool isPrint = true);
};

__GS_DDS4CPP_END_DECLS

#endif /*__GSTONE_ERRORINFO_API_H*/
