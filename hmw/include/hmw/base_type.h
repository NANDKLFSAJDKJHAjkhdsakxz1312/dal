#ifndef __HMW_BASE_TYPE__
#define __HMW_BASE_TYPE__

#include <stdint.h>

#ifdef __cplusplus
extern "C"
{
#endif

typedef struct Duration_t
{
    long sec;
    unsigned long nanosec;
} Duration_t;

typedef struct Time_t
{
    long sec;
    unsigned long nanosec;
} Time_t;

typedef uint8_t octet;
typedef uint8_t boolean;

#define HANDLE_TYPE_NATIVE long
typedef HANDLE_TYPE_NATIVE InstanceHandle_t;

#define DOMAINID_TYPE_NATIVE long
typedef DOMAINID_TYPE_NATIVE DomainId_t;

// #define NULL ((void *)0)

// TODO
#define UNDEFINED_TYPE_NATIVE long
typedef UNDEFINED_TYPE_NATIVE STRING;
typedef UNDEFINED_TYPE_NATIVE STRINGSeq;

typedef UNDEFINED_TYPE_NATIVE ParticipantBuiltinTopicData;
typedef UNDEFINED_TYPE_NATIVE TopicBuiltinTopicData;
typedef UNDEFINED_TYPE_NATIVE InstanceHandleSeq;

typedef UNDEFINED_TYPE_NATIVE ContentFilteredTopic;
typedef UNDEFINED_TYPE_NATIVE MultiTopic;

typedef UNDEFINED_TYPE_NATIVE QosPolicyCountSeq;

#ifdef __cplusplus
}
#endif

#endif // __HMW_BASE_TYPE__