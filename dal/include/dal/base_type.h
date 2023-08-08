/*
  © 2022 BLACK SESAME TECHNOLOGIES
 All rights reserved.
 (This product is licensed to: [Hanhai-ADSP Autonomous Driving Solution Platform]
 This computer software is protected by copyright law and international treaties.
 Use, reproduction, or distribution of this software is subject to the license agreement between you
 and Black Sesame Technologies. Unauthorized reproduction or distribution of this program, or any
 portion of it, may result in severe civil and criminal penalties and will be prosecuted to the
 maximum extent possible under the law.
*/

#ifndef _DAL_BASE_TYPE_
#define _DAL_BASE_TYPE_

#include <stdint.h>
#include <stddef.h>

#include "sequence_base.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct dal_duration_s
{
    long sec;
    unsigned long nanosec;
} dal_duration_t;

typedef struct dal_time_s
{
    long sec;
    unsigned long nanosec;
} dal_time_t;

typedef uint8_t octet;
typedef uint8_t BOOLEAN;

#define DAL_TRUE (uint8_t)(1)
#define DAL_FALSE (uint8_t)(0)

#define DOMAINID_TYPE_NATIVE long
typedef DOMAINID_TYPE_NATIVE dal_domain_id;

// TODO:
#define UNDEFINED_TYPE_NATIVE long

typedef UNDEFINED_TYPE_NATIVE ParticipantBuiltinTopicData;
typedef UNDEFINED_TYPE_NATIVE TopicBuiltinTopicData;
typedef SEQUENCE(dal_instance_handle_t) InstanceHandleSeq;
typedef UNDEFINED_TYPE_NATIVE SubscriptionBuiltinTopicData;
typedef UNDEFINED_TYPE_NATIVE PublicationBuiltinTopicData;

typedef UNDEFINED_TYPE_NATIVE dal_content_filtered_topic;
typedef UNDEFINED_TYPE_NATIVE dal_multi_topic;

typedef SEQUENCE(QosPolicyCount) QosPolicyCountSeq;

typedef void* dal_data;
typedef SEQUENCE(dal_data) DataSeq;
typedef SEQUENCE(DataReader) DataReaderSeq;
typedef UNDEFINED_TYPE_NATIVE dal_status_condition;

typedef UNDEFINED_TYPE_NATIVE ReadCondition;
typedef UNDEFINED_TYPE_NATIVE QueryCondition;
typedef SEQUENCE(dal_sample_info_t) dal_sample_info_seq_t;

#ifdef __cplusplus
}
#endif

#endif  // _DAL_BASE_TYPE_