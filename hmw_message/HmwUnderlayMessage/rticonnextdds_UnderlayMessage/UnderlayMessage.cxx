

/*
WARNING: THIS FILE IS AUTO-GENERATED. DO NOT MODIFY.

This file was generated from UnderlayMessage.idl 
using RTI Code Generator (rtiddsgen) version 3.1.1.
The rtiddsgen tool is part of the RTI Connext DDS distribution.
For more information, type 'rtiddsgen -help' at a command shell
or consult the Code Generator User's Manual.
*/

#ifndef NDDS_STANDALONE_TYPE
#ifndef ndds_cpp_h
#include "ndds/ndds_cpp.h"
#endif
#ifndef dds_c_log_impl_h              
#include "dds_c/dds_c_log_impl.h"                                
#endif 
#ifndef dds_c_log_infrastructure_h                      
#include "dds_c/dds_c_infrastructure_impl.h"       
#endif 

#ifndef cdr_type_h
#include "cdr/cdr_type.h"
#endif    

#ifndef osapi_heap_h
#include "osapi/osapi_heap.h" 
#endif
#else
#include "ndds_standalone_type.h"
#endif

#include "UnderlayMessage.h"

#ifndef NDDS_STANDALONE_TYPE
#include "UnderlayMessagePlugin.h"
#endif

#include <new>

/* ========================================================================= */
const char *UnderlayMessageTYPENAME = "UnderlayMessage";

#ifndef NDDS_STANDALONE_TYPE
DDS_TypeCode * UnderlayMessage_get_typecode(void)
{
    static RTIBool is_initialized = RTI_FALSE;

    static DDS_TypeCode UnderlayMessage_g_tc_data_sequence = DDS_INITIALIZE_SEQUENCE_TYPECODE((2147483647L),NULL);
    static DDS_TypeCode UnderlayMessage_g_tc_datatype_sequence = DDS_INITIALIZE_SEQUENCE_TYPECODE((2147483647L),NULL);
    static DDS_TypeCode UnderlayMessage_g_tc_sender_id_sequence = DDS_INITIALIZE_SEQUENCE_TYPECODE((2147483647L),NULL);
    static DDS_TypeCode UnderlayMessage_g_tc_spare_id_sequence = DDS_INITIALIZE_SEQUENCE_TYPECODE((2147483647L),NULL);

    static DDS_TypeCode_Member UnderlayMessage_g_tc_members[7]=
    {

        {
            (char *)"timestamp",/* Member name */
            {
                0,/* Representation ID */
                DDS_BOOLEAN_FALSE,/* Is a pointer? */
                -1, /* Bitfield bits */
                NULL/* Member type code is assigned later */
            },
            0, /* Ignored */
            0, /* Ignored */
            0, /* Ignored */
            NULL, /* Ignored */
            RTI_CDR_REQUIRED_MEMBER, /* Is a key? */
            DDS_PUBLIC_MEMBER,/* Member visibility */
            1,
            NULL, /* Ignored */
            RTICdrTypeCodeAnnotations_INITIALIZER
        }, 
        {
            (char *)"seq",/* Member name */
            {
                1,/* Representation ID */
                DDS_BOOLEAN_FALSE,/* Is a pointer? */
                -1, /* Bitfield bits */
                NULL/* Member type code is assigned later */
            },
            0, /* Ignored */
            0, /* Ignored */
            0, /* Ignored */
            NULL, /* Ignored */
            RTI_CDR_KEY_MEMBER , /* Is a key? */
            DDS_PUBLIC_MEMBER,/* Member visibility */
            1,
            NULL, /* Ignored */
            RTICdrTypeCodeAnnotations_INITIALIZER
        }, 
        {
            (char *)"data",/* Member name */
            {
                2,/* Representation ID */
                DDS_BOOLEAN_FALSE,/* Is a pointer? */
                -1, /* Bitfield bits */
                NULL/* Member type code is assigned later */
            },
            0, /* Ignored */
            0, /* Ignored */
            0, /* Ignored */
            NULL, /* Ignored */
            RTI_CDR_REQUIRED_MEMBER, /* Is a key? */
            DDS_PUBLIC_MEMBER,/* Member visibility */
            1,
            NULL, /* Ignored */
            RTICdrTypeCodeAnnotations_INITIALIZER
        }, 
        {
            (char *)"datatype",/* Member name */
            {
                3,/* Representation ID */
                DDS_BOOLEAN_FALSE,/* Is a pointer? */
                -1, /* Bitfield bits */
                NULL/* Member type code is assigned later */
            },
            0, /* Ignored */
            0, /* Ignored */
            0, /* Ignored */
            NULL, /* Ignored */
            RTI_CDR_REQUIRED_MEMBER, /* Is a key? */
            DDS_PUBLIC_MEMBER,/* Member visibility */
            1,
            NULL, /* Ignored */
            RTICdrTypeCodeAnnotations_INITIALIZER
        }, 
        {
            (char *)"seq_num",/* Member name */
            {
                4,/* Representation ID */
                DDS_BOOLEAN_FALSE,/* Is a pointer? */
                -1, /* Bitfield bits */
                NULL/* Member type code is assigned later */
            },
            0, /* Ignored */
            0, /* Ignored */
            0, /* Ignored */
            NULL, /* Ignored */
            RTI_CDR_REQUIRED_MEMBER, /* Is a key? */
            DDS_PUBLIC_MEMBER,/* Member visibility */
            1,
            NULL, /* Ignored */
            RTICdrTypeCodeAnnotations_INITIALIZER
        }, 
        {
            (char *)"sender_id",/* Member name */
            {
                5,/* Representation ID */
                DDS_BOOLEAN_FALSE,/* Is a pointer? */
                -1, /* Bitfield bits */
                NULL/* Member type code is assigned later */
            },
            0, /* Ignored */
            0, /* Ignored */
            0, /* Ignored */
            NULL, /* Ignored */
            RTI_CDR_REQUIRED_MEMBER, /* Is a key? */
            DDS_PUBLIC_MEMBER,/* Member visibility */
            1,
            NULL, /* Ignored */
            RTICdrTypeCodeAnnotations_INITIALIZER
        }, 
        {
            (char *)"spare_id",/* Member name */
            {
                6,/* Representation ID */
                DDS_BOOLEAN_FALSE,/* Is a pointer? */
                -1, /* Bitfield bits */
                NULL/* Member type code is assigned later */
            },
            0, /* Ignored */
            0, /* Ignored */
            0, /* Ignored */
            NULL, /* Ignored */
            RTI_CDR_REQUIRED_MEMBER, /* Is a key? */
            DDS_PUBLIC_MEMBER,/* Member visibility */
            1,
            NULL, /* Ignored */
            RTICdrTypeCodeAnnotations_INITIALIZER
        }
    };

    static DDS_TypeCode UnderlayMessage_g_tc =
    {{
            DDS_TK_STRUCT, /* Kind */
            DDS_BOOLEAN_FALSE, /* Ignored */
            -1, /*Ignored*/
            (char *)"UnderlayMessage", /* Name */
            NULL, /* Ignored */      
            0, /* Ignored */
            0, /* Ignored */
            NULL, /* Ignored */
            7, /* Number of members */
            UnderlayMessage_g_tc_members, /* Members */
            DDS_VM_NONE, /* Ignored */
            RTICdrTypeCodeAnnotations_INITIALIZER,
            DDS_BOOLEAN_TRUE, /* _isCopyable */
            NULL, /* _sampleAccessInfo: assigned later */
            NULL /* _typePlugin: assigned later */
        }}; /* Type code for UnderlayMessage*/

    if (is_initialized) {
        return &UnderlayMessage_g_tc;
    }

    UnderlayMessage_g_tc._data._annotations._allowedDataRepresentationMask = 5;

    UnderlayMessage_g_tc_data_sequence._data._typeCode = (RTICdrTypeCode *)&DDS_g_tc_octet_w_new;
    UnderlayMessage_g_tc_data_sequence._data._sampleAccessInfo = &DDS_g_sai_octet_seq;
    UnderlayMessage_g_tc_datatype_sequence._data._typeCode = (RTICdrTypeCode *)&DDS_g_tc_octet_w_new;
    UnderlayMessage_g_tc_datatype_sequence._data._sampleAccessInfo = &DDS_g_sai_octet_seq;
    UnderlayMessage_g_tc_sender_id_sequence._data._typeCode = (RTICdrTypeCode *)&DDS_g_tc_octet_w_new;
    UnderlayMessage_g_tc_sender_id_sequence._data._sampleAccessInfo = &DDS_g_sai_octet_seq;
    UnderlayMessage_g_tc_spare_id_sequence._data._typeCode = (RTICdrTypeCode *)&DDS_g_tc_octet_w_new;
    UnderlayMessage_g_tc_spare_id_sequence._data._sampleAccessInfo = &DDS_g_sai_octet_seq;
    UnderlayMessage_g_tc_members[0]._representation._typeCode = (RTICdrTypeCode *)&DDS_g_tc_long_w_new;
    UnderlayMessage_g_tc_members[1]._representation._typeCode = (RTICdrTypeCode *)&DDS_g_tc_long_w_new;
    UnderlayMessage_g_tc_members[2]._representation._typeCode = (RTICdrTypeCode *)& UnderlayMessage_g_tc_data_sequence;
    UnderlayMessage_g_tc_members[3]._representation._typeCode = (RTICdrTypeCode *)& UnderlayMessage_g_tc_datatype_sequence;
    UnderlayMessage_g_tc_members[4]._representation._typeCode = (RTICdrTypeCode *)&DDS_g_tc_ulonglong_w_new;
    UnderlayMessage_g_tc_members[5]._representation._typeCode = (RTICdrTypeCode *)& UnderlayMessage_g_tc_sender_id_sequence;
    UnderlayMessage_g_tc_members[6]._representation._typeCode = (RTICdrTypeCode *)& UnderlayMessage_g_tc_spare_id_sequence;

    /* Initialize the values for member annotations. */
    UnderlayMessage_g_tc_members[0]._annotations._defaultValue._d = RTI_XCDR_TK_LONG;
    UnderlayMessage_g_tc_members[0]._annotations._defaultValue._u.long_value = 0;
    UnderlayMessage_g_tc_members[0]._annotations._minValue._d = RTI_XCDR_TK_LONG;
    UnderlayMessage_g_tc_members[0]._annotations._minValue._u.long_value = RTIXCdrLong_MIN;
    UnderlayMessage_g_tc_members[0]._annotations._maxValue._d = RTI_XCDR_TK_LONG;
    UnderlayMessage_g_tc_members[0]._annotations._maxValue._u.long_value = RTIXCdrLong_MAX;

    UnderlayMessage_g_tc_members[1]._annotations._defaultValue._d = RTI_XCDR_TK_LONG;
    UnderlayMessage_g_tc_members[1]._annotations._defaultValue._u.long_value = 0;
    UnderlayMessage_g_tc_members[1]._annotations._minValue._d = RTI_XCDR_TK_LONG;
    UnderlayMessage_g_tc_members[1]._annotations._minValue._u.long_value = RTIXCdrLong_MIN;
    UnderlayMessage_g_tc_members[1]._annotations._maxValue._d = RTI_XCDR_TK_LONG;
    UnderlayMessage_g_tc_members[1]._annotations._maxValue._u.long_value = RTIXCdrLong_MAX;

    UnderlayMessage_g_tc_members[4]._annotations._defaultValue._d = RTI_XCDR_TK_ULONGLONG;
    UnderlayMessage_g_tc_members[4]._annotations._defaultValue._u.ulong_long_value = 0ull;
    UnderlayMessage_g_tc_members[4]._annotations._minValue._d = RTI_XCDR_TK_ULONGLONG;
    UnderlayMessage_g_tc_members[4]._annotations._minValue._u.ulong_long_value = RTIXCdrUnsignedLongLong_MIN;
    UnderlayMessage_g_tc_members[4]._annotations._maxValue._d = RTI_XCDR_TK_ULONGLONG;
    UnderlayMessage_g_tc_members[4]._annotations._maxValue._u.ulong_long_value = RTIXCdrUnsignedLongLong_MAX;

    UnderlayMessage_g_tc._data._sampleAccessInfo =
    UnderlayMessage_get_sample_access_info();
    UnderlayMessage_g_tc._data._typePlugin =
    UnderlayMessage_get_type_plugin_info();    

    is_initialized = RTI_TRUE;

    return &UnderlayMessage_g_tc;
}

#define TSeq UnderlayMessageSeq
#define T UnderlayMessage
#include "dds_cpp/generic/dds_cpp_data_TInterpreterSupport.gen"
#undef T
#undef TSeq

RTIXCdrSampleAccessInfo *UnderlayMessage_get_sample_seq_access_info()
{
    static RTIXCdrSampleAccessInfo UnderlayMessage_g_seqSampleAccessInfo = {
        RTI_XCDR_TYPE_BINDING_CPP, \
        {sizeof(UnderlayMessageSeq),0,0,0}, \
        RTI_XCDR_FALSE, \
        DDS_Sequence_get_member_value_pointer, \
        UnderlayMessageSeq_set_member_element_count, \
        NULL, \
        NULL, \
        NULL \
    };

    return &UnderlayMessage_g_seqSampleAccessInfo;
}

RTIXCdrSampleAccessInfo *UnderlayMessage_get_sample_access_info()
{
    static RTIBool is_initialized = RTI_FALSE;

    UnderlayMessage *sample;

    static RTIXCdrMemberAccessInfo UnderlayMessage_g_memberAccessInfos[7] =
    {RTIXCdrMemberAccessInfo_INITIALIZER};

    static RTIXCdrSampleAccessInfo UnderlayMessage_g_sampleAccessInfo = 
    RTIXCdrSampleAccessInfo_INITIALIZER;

    if (is_initialized) {
        return (RTIXCdrSampleAccessInfo*) &UnderlayMessage_g_sampleAccessInfo;
    }

    RTIXCdrHeap_allocateStruct(
        &sample, 
        UnderlayMessage);
    if (sample == NULL) {
        return NULL;
    }

    UnderlayMessage_g_memberAccessInfos[0].bindingMemberValueOffset[0] = 
    (RTIXCdrUnsignedLong) ((char *)&sample->timestamp - (char *)sample);

    UnderlayMessage_g_memberAccessInfos[1].bindingMemberValueOffset[0] = 
    (RTIXCdrUnsignedLong) ((char *)&sample->seq - (char *)sample);

    UnderlayMessage_g_memberAccessInfos[2].bindingMemberValueOffset[0] = 
    (RTIXCdrUnsignedLong) ((char *)&sample->data - (char *)sample);

    UnderlayMessage_g_memberAccessInfos[3].bindingMemberValueOffset[0] = 
    (RTIXCdrUnsignedLong) ((char *)&sample->datatype - (char *)sample);

    UnderlayMessage_g_memberAccessInfos[4].bindingMemberValueOffset[0] = 
    (RTIXCdrUnsignedLong) ((char *)&sample->seq_num - (char *)sample);

    UnderlayMessage_g_memberAccessInfos[5].bindingMemberValueOffset[0] = 
    (RTIXCdrUnsignedLong) ((char *)&sample->sender_id - (char *)sample);

    UnderlayMessage_g_memberAccessInfos[6].bindingMemberValueOffset[0] = 
    (RTIXCdrUnsignedLong) ((char *)&sample->spare_id - (char *)sample);

    UnderlayMessage_g_sampleAccessInfo.memberAccessInfos = 
    UnderlayMessage_g_memberAccessInfos;

    {
        size_t candidateTypeSize = sizeof(UnderlayMessage);

        if (candidateTypeSize > RTIXCdrLong_MAX) {
            UnderlayMessage_g_sampleAccessInfo.typeSize[0] =
            RTIXCdrLong_MAX;
        } else {
            UnderlayMessage_g_sampleAccessInfo.typeSize[0] =
            (RTIXCdrUnsignedLong) candidateTypeSize;
        }
    }

    UnderlayMessage_g_sampleAccessInfo.useGetMemberValueOnlyWithRef =
    RTI_XCDR_TRUE;

    UnderlayMessage_g_sampleAccessInfo.getMemberValuePointerFcn = 
    UnderlayMessage_get_member_value_pointer;

    UnderlayMessage_g_sampleAccessInfo.languageBinding = 
    RTI_XCDR_TYPE_BINDING_CPP ;

    RTIXCdrHeap_freeStruct(sample);
    is_initialized = RTI_TRUE;
    return (RTIXCdrSampleAccessInfo*) &UnderlayMessage_g_sampleAccessInfo;
}

RTIXCdrTypePlugin *UnderlayMessage_get_type_plugin_info()
{
    static RTIXCdrTypePlugin UnderlayMessage_g_typePlugin = 
    {
        NULL, /* serialize */
        NULL, /* serialize_key */
        NULL, /* deserialize_sample */
        NULL, /* deserialize_key_sample */
        NULL, /* skip */
        NULL, /* get_serialized_sample_size */
        NULL, /* get_serialized_sample_max_size_ex */
        NULL, /* get_serialized_key_max_size_ex */
        NULL, /* get_serialized_sample_min_size */
        NULL, /* serialized_sample_to_key */
        (RTIXCdrTypePluginInitializeSampleFunction) 
        UnderlayMessage_initialize_ex,
        NULL,
        (RTIXCdrTypePluginFinalizeSampleFunction)
        UnderlayMessage_finalize_w_return,
        NULL
    };

    return &UnderlayMessage_g_typePlugin;
}
#endif

RTIBool UnderlayMessage_initialize(
    UnderlayMessage* sample) {
    return UnderlayMessage_initialize_ex(sample,RTI_TRUE,RTI_TRUE);
}

RTIBool UnderlayMessage_initialize_ex(
    UnderlayMessage* sample,RTIBool allocatePointers, RTIBool allocateMemory)
{

    struct DDS_TypeAllocationParams_t allocParams =
    DDS_TYPE_ALLOCATION_PARAMS_DEFAULT;

    allocParams.allocate_pointers =  (DDS_Boolean)allocatePointers;
    allocParams.allocate_memory = (DDS_Boolean)allocateMemory;

    return UnderlayMessage_initialize_w_params(
        sample,&allocParams);

}

RTIBool UnderlayMessage_initialize_w_params(
    UnderlayMessage* sample, const struct DDS_TypeAllocationParams_t * allocParams)
{

    void* buffer = NULL;
    if (buffer) {} /* To avoid warnings */

    if (sample == NULL) {
        return RTI_FALSE;
    }
    if (allocParams == NULL) {
        return RTI_FALSE;
    }

    sample->timestamp = 0;

    sample->seq = 0;

    if (allocParams->allocate_memory) {
        if(!DDS_OctetSeq_initialize(&sample->data  )){
            return RTI_FALSE;
        }
        if(!DDS_OctetSeq_set_absolute_maximum(&sample->data , (2147483647L))){
            return RTI_FALSE;
        }
        if (!DDS_OctetSeq_set_maximum(&sample->data , (2147483647L))) {
            return RTI_FALSE;
        }
    } else { 
        if(!DDS_OctetSeq_set_length(&sample->data, 0)){
            return RTI_FALSE;
        }    
    }
    if (allocParams->allocate_memory) {
        if(!DDS_OctetSeq_initialize(&sample->datatype  )){
            return RTI_FALSE;
        }
        if(!DDS_OctetSeq_set_absolute_maximum(&sample->datatype , (2147483647L))){
            return RTI_FALSE;
        }
        if (!DDS_OctetSeq_set_maximum(&sample->datatype , (2147483647L))) {
            return RTI_FALSE;
        }
    } else { 
        if(!DDS_OctetSeq_set_length(&sample->datatype, 0)){
            return RTI_FALSE;
        }    
    }
    sample->seq_num = 0ull;

    if (allocParams->allocate_memory) {
        if(!DDS_OctetSeq_initialize(&sample->sender_id  )){
            return RTI_FALSE;
        }
        if(!DDS_OctetSeq_set_absolute_maximum(&sample->sender_id , (2147483647L))){
            return RTI_FALSE;
        }
        if (!DDS_OctetSeq_set_maximum(&sample->sender_id , (2147483647L))) {
            return RTI_FALSE;
        }
    } else { 
        if(!DDS_OctetSeq_set_length(&sample->sender_id, 0)){
            return RTI_FALSE;
        }    
    }
    if (allocParams->allocate_memory) {
        if(!DDS_OctetSeq_initialize(&sample->spare_id  )){
            return RTI_FALSE;
        }
        if(!DDS_OctetSeq_set_absolute_maximum(&sample->spare_id , (2147483647L))){
            return RTI_FALSE;
        }
        if (!DDS_OctetSeq_set_maximum(&sample->spare_id , (2147483647L))) {
            return RTI_FALSE;
        }
    } else { 
        if(!DDS_OctetSeq_set_length(&sample->spare_id, 0)){
            return RTI_FALSE;
        }    
    }
    return RTI_TRUE;
}

RTIBool UnderlayMessage_finalize_w_return(
    UnderlayMessage* sample)
{
    UnderlayMessage_finalize_ex(sample, RTI_TRUE);

    return RTI_TRUE;
}

void UnderlayMessage_finalize(
    UnderlayMessage* sample)
{

    UnderlayMessage_finalize_ex(sample,RTI_TRUE);
}

void UnderlayMessage_finalize_ex(
    UnderlayMessage* sample,RTIBool deletePointers)
{
    struct DDS_TypeDeallocationParams_t deallocParams =
    DDS_TYPE_DEALLOCATION_PARAMS_DEFAULT;

    if (sample==NULL) {
        return;
    } 

    deallocParams.delete_pointers = (DDS_Boolean)deletePointers;

    UnderlayMessage_finalize_w_params(
        sample,&deallocParams);
}

void UnderlayMessage_finalize_w_params(
    UnderlayMessage* sample,const struct DDS_TypeDeallocationParams_t * deallocParams)
{

    if (sample==NULL) {
        return;
    }

    if (deallocParams == NULL) {
        return;
    }

    if(!DDS_OctetSeq_finalize(&sample->data)){
        return;
    }

    if(!DDS_OctetSeq_finalize(&sample->datatype)){
        return;
    }

    if(!DDS_OctetSeq_finalize(&sample->sender_id)){
        return;
    }

    if(!DDS_OctetSeq_finalize(&sample->spare_id)){
        return;
    }

}

void UnderlayMessage_finalize_optional_members(
    UnderlayMessage* sample, RTIBool deletePointers)
{
    struct DDS_TypeDeallocationParams_t deallocParamsTmp =
    DDS_TYPE_DEALLOCATION_PARAMS_DEFAULT;
    struct DDS_TypeDeallocationParams_t * deallocParams =
    &deallocParamsTmp;

    if (sample==NULL) {
        return;
    } 
    if (deallocParams) {} /* To avoid warnings */

    deallocParamsTmp.delete_pointers = (DDS_Boolean)deletePointers;
    deallocParamsTmp.delete_optional_members = DDS_BOOLEAN_TRUE;

}

RTIBool UnderlayMessage_copy(
    UnderlayMessage* dst,
    const UnderlayMessage* src)
{
    try {

        if (dst == NULL || src == NULL) {
            return RTI_FALSE;
        }

        if (!RTICdrType_copyLong (
            &dst->timestamp, &src->timestamp)) { 
            return RTI_FALSE;
        }
        if (!RTICdrType_copyLong (
            &dst->seq, &src->seq)) { 
            return RTI_FALSE;
        }
        if (!DDS_OctetSeq_copy(&dst->data ,
        &src->data )) {
            return RTI_FALSE;
        }
        if (!DDS_OctetSeq_copy(&dst->datatype ,
        &src->datatype )) {
            return RTI_FALSE;
        }
        if (!RTICdrType_copyUnsignedLongLong (
            &dst->seq_num, &src->seq_num)) { 
            return RTI_FALSE;
        }
        if (!DDS_OctetSeq_copy(&dst->sender_id ,
        &src->sender_id )) {
            return RTI_FALSE;
        }
        if (!DDS_OctetSeq_copy(&dst->spare_id ,
        &src->spare_id )) {
            return RTI_FALSE;
        }

        return RTI_TRUE;

    } catch (const std::bad_alloc&) {
        return RTI_FALSE;
    }
}

/**
* <<IMPLEMENTATION>>
*
* Defines:  TSeq, T
*
* Configure and implement 'UnderlayMessage' sequence class.
*/
#define T UnderlayMessage
#define TSeq UnderlayMessageSeq

#define T_initialize_w_params UnderlayMessage_initialize_w_params

#define T_finalize_w_params   UnderlayMessage_finalize_w_params
#define T_copy       UnderlayMessage_copy

#ifndef NDDS_STANDALONE_TYPE
#include "dds_c/generic/dds_c_sequence_TSeq.gen"
#include "dds_cpp/generic/dds_cpp_sequence_TSeq.gen"
#else
#include "dds_c_sequence_TSeq.gen"
#include "dds_cpp_sequence_TSeq.gen"
#endif

#undef T_copy
#undef T_finalize_w_params

#undef T_initialize_w_params

#undef TSeq
#undef T

#ifndef NDDS_STANDALONE_TYPE
namespace rti { 
    namespace xcdr {
        const RTIXCdrTypeCode * type_code<UnderlayMessage>::get() 
        {
            return (const RTIXCdrTypeCode *) UnderlayMessage_get_typecode();
        }

    } 
}
#endif
