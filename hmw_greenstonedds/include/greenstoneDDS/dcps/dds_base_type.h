/*
Author: zz
*Date: 2020/12/13
Desc:
*/
#ifndef __GSTONE_DDS_BASE_TYPE_H
#define __GSTONE_DDS_BASE_TYPE_H

#include <memory>
#include <string.h>
#include "dcps_os_type.h"
#include "gs_dds_def.h"
#include "rtps/InstanceHandle.h"
#include "rtps/Duration.h"

__GS_DDS4CPP_BEGIN_DECLS

namespace DDS 
{
    typedef dc_os_int32 ReturnCode_t;
    typedef dc_os_uint32 DomainId_t;
    typedef dc_os_int64 Time_t;

    typedef dc_os_void XVoid;
    typedef dc_os_boolean GSTONE_BOOLEAN;
    typedef dc_os_int32 GSTONE_INT32;
    typedef dc_os_uint32 GSTONE_UINT32;
    typedef dc_os_uint64 GSTONE_UINT64;
    typedef dc_os_uchar GSTONE_UCHAR;

    const DDS::InstanceHandle_t HANDLE_NIL;

    //return codes
    const ReturnCode_t RETCODE_OK = 0;
    const ReturnCode_t RETCODE_ERROR = 1;
    const ReturnCode_t RETCODE_UNSUPPORTED = 2;
    const ReturnCode_t RETCODE_BAD_PARAMETER = 3;
    const ReturnCode_t RETCODE_PRECONDITION_NOT_MET = 4;
    const ReturnCode_t RETCODE_OUT_OF_RESOURCES = 5;
    const ReturnCode_t RETCODE_NOT_ENABLED = 6;
    const ReturnCode_t RETCODE_IMMUTABLE_POLICY = 7;
    const ReturnCode_t RETCODE_INCONSISTENT_POLICY = 8;
    const ReturnCode_t RETCODE_ALREADY_DELETED = 9;
    const ReturnCode_t RETCODE_TIMEOUT = 10;
    const ReturnCode_t RETCODE_NO_DATA = 11;
    const ReturnCode_t RETCODE_ILLEGAL_OPERATION = 12;
    const ReturnCode_t RETCODE_NOT_ALLOW_BY_SECURITY = 20;

    typedef dc_os_uint32 QosPolicyId_t;
    typedef dc_os_uint32 SampleStateMask;
    constexpr SampleStateMask ANY_SAMPLE_STATE{0xffff};
    enum SampleStateKind
    {
        READ_SAMPLE_STATE = 0x0001 << 0,
        NOT_READ_SAMPLE_STATE = 0x0001 << 1,
    };

    typedef dc_os_uint32 ViewStateMask;
    constexpr ViewStateMask ANY_VIEW_STATE{0xffff};
    enum ViewStateKind
    {
        NEW_VIEW_STATE = 0x0001 << 0,
        NOT_NEW_VIEW_STATE = 0x0001 << 1,
    };

    typedef dc_os_uint32 InstanceStateMask;
    constexpr InstanceStateMask ANY_INSTANCE_STATE{0xffff};
    enum InstanceStateKind
    {
        ALIVE_INSTANCE_STATE = 0x0001 << 0,
        NOT_ALIVE_DISPOSED_INSTANCE_STATE = 0x0001 << 1,
        NOT_ALIVE_NO_WRITERS_INSTANCE_STATE = 0x0001 << 2,
    };

    typedef enum StatusKind
    {
        INCONSISTENT_TOPIC_STATUS         = 0x0001 << 0,  // topic
        OFFERED_DEADLINE_MISSED_STATUS    = 0x0001 << 1,  // reader
        REQUESTED_DEADLINE_MISSED_STATUS  = 0x0001 << 2,  // writer
        OFFERED_INCOMPATIBLE_QOS_STATUS   = 0x0001 << 5,  // reader
        REQUESTED_INCOMPATIBLE_QOS_STATUS = 0x0001 << 6,  // writer
        SAMPLE_LOST_STATUS                = 0x0001 << 7,  // reader
        SAMPLE_REJECTED_STATUS            = 0x0001 << 8,  // reader
        DATA_ON_READERS_STATUS            = 0x0001 << 9,  // reader
        DATA_AVAILABLE_STATUS             = 0x0001 << 10, // reader
        LIVELINESS_LOST_STATUS            = 0x0001 << 11, // writer
        LIVELINESS_CHANGED_STATUS         = 0x0001 << 12, // writer
        PUBLICATION_MATCHED_STATUS        = 0x0001 << 13, // writer
        SUBSCRIPTION_MATCHED_STATUS       = 0x0001 << 14  // reader
    }EStatusKind;

    //Status to support liseners and conditions
    typedef dc_os_uint32 StatusMask;
    constexpr StatusMask EmptyStatusMask = 0x0000;
    constexpr StatusMask AllStatusMask = DDS::StatusKind::INCONSISTENT_TOPIC_STATUS |
                                         DDS::StatusKind::DATA_ON_READERS_STATUS |
                                         DDS::StatusKind::SAMPLE_REJECTED_STATUS |
                                         DDS::StatusKind::LIVELINESS_CHANGED_STATUS |
                                         DDS::StatusKind::REQUESTED_DEADLINE_MISSED_STATUS |
                                         DDS::StatusKind::REQUESTED_INCOMPATIBLE_QOS_STATUS |
                                         DDS::StatusKind::DATA_AVAILABLE_STATUS |
                                         DDS::StatusKind::SAMPLE_LOST_STATUS |
                                         DDS::StatusKind::SUBSCRIPTION_MATCHED_STATUS |
                                         DDS::StatusKind::LIVELINESS_LOST_STATUS |
                                         DDS::StatusKind::OFFERED_DEADLINE_MISSED_STATUS |
                                         DDS::StatusKind::OFFERED_INCOMPATIBLE_QOS_STATUS |
                                         DDS::StatusKind::PUBLICATION_MATCHED_STATUS;

    //sampleRejctStatusKInd
    enum SampleRejectedStatusKind
    {
        NOT_REJECTED = 0,
        REJECTED_BY_INSTANCES_LIMIT,
        REJECTED_BY_SAMPLES_LIMIT,
        REJECTED_BY_SAMPLES_PRE_INSTANCE_LIMIT
    };

    enum class ObjectType
    {
        UNDEFINED=0,
        WAITSET,
        LISTENER,
        DOMAINPARTICIPANTLISTENER,
        PUBLISHERLISTENER,
        SUBSCRIBERLISTENER,
        DATAREADERLISTENER,
        DATAWRITERLISTENER,
        TOPICLISTENER,
        CONDITION,
        STATUSCONDITION,
        GUARDCONDITION,
        READCONDITION,
        QUERYCONDITION,
        DOMAINPARTICIPANT,
        PUBLISHER,
        SUBSCRIBER,
        DATAWRITER,
        DATAREADER,
        DATAREADERVIEW,
        TOPICDESCRIPTION,
        TOPIC,
        CONTENTFILTEREDTOPIC,
    };

    enum class EntityType
    {
        UNDEFINED=0,
        DOMAINPARTICIPANT,
        PUBLISHER,
        SUBSCRIBER,
        DATAWRITER,
        DATAREADER,
        TOPIC,
    };

    typedef struct GS_DDS4CPP_API SampleInfo
    {
        SampleStateMask sample_state;
        ViewStateMask view_state;
        InstanceStateMask instance_state;
        GSTONE_UINT32 disposed_generation_count;
        GSTONE_UINT32 no_writers_generation_count;
        GSTONE_UINT32 sample_rank;
        GSTONE_UINT32 generation_rank;
        GSTONE_UINT32 absolute_generation_rank;
        Duration_t source_timestamp;
        DDS::InstanceHandle_t instance_handle;
        DDS::InstanceHandle_t publication_handle;
        GSTONE_BOOLEAN valid_data;
        SampleInfo(){
            sample_state = READ_SAMPLE_STATE;
            view_state = NEW_VIEW_STATE;
            instance_state = ALIVE_INSTANCE_STATE;
            disposed_generation_count = 0;
            no_writers_generation_count = 0;
            sample_rank = 0;
            generation_rank = 0;
            absolute_generation_rank = 0;
            valid_data = false;
        }

    }SSampleInfo;
}

__GS_DDS4CPP_END_DECLS

#endif
