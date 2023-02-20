/*
  © 2022 BLACK SESAME TECHNOLOGIES
 All rights reserved.
 (This product is licensed to: [Hanhai-ADSP Autonomous Driving Solution Platform]
 This computer software is protected by copyright law and international treaties.
 Use, reproduction, or distribution of this software is subject to the license agreement between you and Black Sesame Technologies.  
 Unauthorized reproduction or distribution of this program, or any portion of it, may result in severe civil and criminal penalties and will be prosecuted to the maximum extent possible under the law.
*/

#ifndef __HMW_BASE_TYPE__
#define __HMW_BASE_TYPE__

#include <stdint.h>
#include <stddef.h>

#include "sequence_base.h"

#ifdef __cplusplus
extern "C"
{
#endif

typedef struct hmw_duration_s
{
    long sec;
    unsigned long nanosec;
} hmw_duration_t;

typedef struct hmw_time_s
{
    long sec;
    unsigned long nanosec;
} hmw_time_t;

typedef uint8_t octet;
typedef uint8_t BOOLEAN;

#define TRUE (uint8_t)(1)
#define FALSE (uint8_t)(0)

#define HANDLE_TYPE_NATIVE long
typedef HANDLE_TYPE_NATIVE InstanceHandle_t;

#define DOMAINID_TYPE_NATIVE long
typedef DOMAINID_TYPE_NATIVE hmw_domain_id;

#define STRING SEQUENCE(char)
// TODO:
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