/*
Author: zz
*Date: 2020/12/13
Desc:
*/
#ifndef __GSTONE_DCPS_OS_TYPE_H
#define __GSTONE_DCPS_OS_TYPE_H

#include "PITypes.h"

#ifdef _USE_DCPLS_SPEC_TYPE

typedef char               dc_os_char;      /* 1 byte   signed integer*/
typedef unsigned char      dc_os_uchar;     /* 1 byte unsigned integer*/
typedef short              dc_os_short;     /* 2 byte   signed integer */
typedef unsigned short        dc_os_ushort;    /* 2 byte unsigned integer */

typedef int                 dc_os_int32;    /* 4 byte   signed integer */
typedef unsigned int       dc_os_uint32;    /* 4 byte unsigned integer */
typedef long long          dc_os_int64;     /* 8 byte   signed integer */
typedef unsigned long long dc_os_uint64;    /* 8 byte unsigned integer */
typedef float              dc_os_float;     /* 4 byte float */
typedef double             dc_os_double;    /* 8 byte float */

//customerized type
typedef bool               dc_os_boolean;  /*1  type*/
typedef unsigned char      dc_os_octet;    /*1 type*/

//void type
typedef void            dc_os_void;

#else

typedef CHAR_T               dc_os_char;      /* 1 byte   signed integer*/
typedef UCHAR_T      dc_os_uchar;     /* 1 byte unsigned integer*/
typedef SHORT              dc_os_short;     /* 2 byte   signed integer */
typedef USHORT        dc_os_ushort;    /* 2 byte unsigned integer */
typedef INT32_T               dc_os_int32;     /* 4 byte   signed integer */
typedef UINT32_T      dc_os_uint32;    /* 4 byte unsigned integer */
typedef INT64_T          dc_os_int64;     /* 8 byte   signed integer */
typedef UINT64_T dc_os_uint64;    /* 8 byte unsigned integer */
typedef float              dc_os_float;     /* 4 byte float */
typedef double             dc_os_double;    /* 8 byte float */

//customerized type
typedef GS_BOOL               dc_os_boolean;  /*1  type*/
typedef UCHAR_T      dc_os_octet;    /*1 type*/
typedef UCHAR_T		 dc_os_octet16[16];

//void type
typedef VOID            dc_os_void;

typedef STRING gstring;
typedef gstring gstring_t;

#endif

typedef dc_os_boolean gbool_t;
typedef dc_os_char gchar_t;
typedef dc_os_int32 gint32_t;
typedef dc_os_uchar guint8_t;
typedef dc_os_void gvoid_t;
typedef dc_os_uchar sec_octet_t;

#endif /*__GSTONE_DCPS_OS_TYPE_H*/
