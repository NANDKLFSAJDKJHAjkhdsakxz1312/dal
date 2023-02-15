#ifndef __HMW_BASE_TYPE__
#define __HMW_BASE_TYPE__

#include <stdint.h>
#include <stddef.h>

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
typedef uint8_t BOOLEAN;

#define TRUE (uint8_t)(1)
#define FALSE (uint8_t)(0)

#define HANDLE_TYPE_NATIVE long
typedef HANDLE_TYPE_NATIVE InstanceHandle_t;

#define DOMAINID_TYPE_NATIVE long
typedef DOMAINID_TYPE_NATIVE hmw_domain_id;

// #define NULL ((void *)0)
#include "sequence_base.h"

#define STRING SEQUENCE(char)
// TODO
#define UNDEFINED_TYPE_NATIVE long
typedef SEQUENCE(char) STRING;
typedef UNDEFINED_TYPE_NATIVE STRINGSeq;

typedef UNDEFINED_TYPE_NATIVE ParticipantBuiltinTopicData;
typedef UNDEFINED_TYPE_NATIVE TopicBuiltinTopicData;
typedef SEQUENCE(InstanceHandle_t) InstanceHandleSeq;
typedef UNDEFINED_TYPE_NATIVE SubscriptionBuiltinTopicData;
typedef UNDEFINED_TYPE_NATIVE PublicationBuiltinTopicData;

typedef UNDEFINED_TYPE_NATIVE ContentFilteredTopic;
typedef UNDEFINED_TYPE_NATIVE MultiTopic;

typedef SEQUENCE(QosPolicyCount) QosPolicyCountSeq;

typedef UNDEFINED_TYPE_NATIVE Data;
typedef SEQUENCE(Data) DataSeq;
typedef SEQUENCE(DataReader) DataReaderSeq;
typedef UNDEFINED_TYPE_NATIVE StatusCondition;

typedef UNDEFINED_TYPE_NATIVE ReadCondition;
typedef UNDEFINED_TYPE_NATIVE QueryCondition;
typedef UNDEFINED_TYPE_NATIVE SampleInfo_t;
typedef SEQUENCE(SampleInfo_t) SampleInfoSeq;


#ifdef __cplusplus
}
#endif

#endif // __HMW_BASE_TYPE__