#ifndef __PITYPES_H__
#define __PITYPES_H__

// all types should follow the type definition in RTPS and DCPS specifications
#include <stdint.h>
#include <string>

/*      source         alias        size */
typedef void           VOID;
typedef bool           GS_BOOL;  // 1 byte
typedef unsigned char  UCHAR_T;  // 1 byte
typedef char           CHAR_T;   // 1 byte
typedef unsigned char  UINT8_T;  // 1 byte
typedef unsigned short USHORT;   // 2 bytes
typedef short          SHORT;    // 2 bytes
typedef unsigned int   UINT32_T; // 4 bytes
typedef int            INT32_T;  // 4 bytes
typedef uint32_t       GS_ULONG; // 4 bytes
typedef int32_t        GS_LONG;  // 4 bytes
typedef uint64_t       UINT64_T; // 8 bytes
typedef int64_t        INT64_T;  // 8 bytes
typedef std::string    STRING;
#if WIN32
typedef int            pid_t;    // 4 bytes
#elif __linux__
//todo
#endif

#endif
