/*
Author: zz
*Date: 2020/12/13
Desc:
*/
#ifndef __GSTONE_OS_IF_H
#define __GSTONE_OS_IF_H


#if WIN32

#ifdef GSTONE_BUILD_DCPSCPP
#define GSTONE_API __declspec(dllexport)
#else
#define GSTONE_API __declspec(dllimport)
#endif

#else
#ifdef GSTONE_BUILD_DCPSCPP
#define GSTONE_API
#else
#define GSTONE_API
#endif
#endif

//add something above
#endif
