#ifndef __HMW_BASE_TYPE__
#define __HMW_BASE_TYPE__

#include <stdint.h>

#ifdef __cplusplus
extern "C"
{
#endif

typedef struct hmw_duration_s
{
    long sec;
    unsigned long nanosec;
} hmw_duration_t;

typedef struct Time_s
{
    long sec;
    unsigned long nanosec;
} Time_t;

typedef uint8_t octet;
typedef uint8_t boolean;

#define HANDLE_TYPE_NATIVE long
typedef HANDLE_TYPE_NATIVE InstanceHandle_t;

#define DOMAINID_TYPE_NATIVE long
typedef DOMAINID_TYPE_NATIVE hmw_domain_id;

// #define NULL ((void *)0)

// TODO
#define UNDEFINED_TYPE_NATIVE long
typedef UNDEFINED_TYPE_NATIVE STRING;
typedef UNDEFINED_TYPE_NATIVE STRINGSeq;

typedef UNDEFINED_TYPE_NATIVE ParticipantBuiltinTopicData;
typedef UNDEFINED_TYPE_NATIVE TopicBuiltinTopicData;
typedef UNDEFINED_TYPE_NATIVE InstanceHandleSeq;
typedef UNDEFINED_TYPE_NATIVE SubscriptionBuiltinTopicData;
typedef UNDEFINED_TYPE_NATIVE PublicationBuiltinTopicData;

typedef UNDEFINED_TYPE_NATIVE ContentFilteredTopic;
typedef UNDEFINED_TYPE_NATIVE MultiTopic;

typedef UNDEFINED_TYPE_NATIVE QosPolicyCountSeq;

typedef UNDEFINED_TYPE_NATIVE Data;
typedef UNDEFINED_TYPE_NATIVE DataSeq;
typedef UNDEFINED_TYPE_NATIVE DataReaderSeq;
typedef UNDEFINED_TYPE_NATIVE StatusCondition;

typedef UNDEFINED_TYPE_NATIVE ReadCondition;
typedef UNDEFINED_TYPE_NATIVE QueryCondition;
typedef UNDEFINED_TYPE_NATIVE SampleInfo_t;
typedef UNDEFINED_TYPE_NATIVE SampleInfoSeq;

#ifdef __cplusplus
}
#endif

#endif // __HMW_BASE_TYPE__