

/*
WARNING: THIS FILE IS AUTO-GENERATED. DO NOT MODIFY.

This file was generated from UnderlayMessage.idl
using RTI Code Generator (rtiddsgen) version 3.1.1.
The rtiddsgen tool is part of the RTI Connext DDS distribution.
For more information, type 'rtiddsgen -help' at a command shell
or consult the Code Generator User's Manual.
*/

#ifndef UnderlayMessage_1067865118_h
#define UnderlayMessage_1067865118_h

#ifndef NDDS_STANDALONE_TYPE
#ifndef ndds_cpp_h
#include "ndds/ndds_cpp.h"
#endif
#include "rti/xcdr/Interpreter.hpp"
#else
#include "ndds_standalone_type.h"
#endif

extern "C" {

    extern const char *UnderlayMessageTYPENAME;

}

struct UnderlayMessageSeq;
#ifndef NDDS_STANDALONE_TYPE
class UnderlayMessageTypeSupport;
class UnderlayMessageDataWriter;
class UnderlayMessageDataReader;
#endif
class UnderlayMessage 
{
  public:
    typedef struct UnderlayMessageSeq Seq;
    #ifndef NDDS_STANDALONE_TYPE
    typedef UnderlayMessageTypeSupport TypeSupport;
    typedef UnderlayMessageDataWriter DataWriter;
    typedef UnderlayMessageDataReader DataReader;
    #endif

    DDS_Long   timestamp ;
    DDS_Long   seq ;
    DDS_OctetSeq  data ;
    DDS_OctetSeq  datatype ;
    DDS_UnsignedLongLong   seq_num ;
    DDS_OctetSeq  sender_id ;
    DDS_OctetSeq  spare_id ;

};
#if (defined(RTI_WIN32) || defined (RTI_WINCE) || defined(RTI_INTIME)) && defined(NDDS_USER_DLL_EXPORT)
/* If the code is building on Windows, start exporting symbols.
*/
#undef NDDSUSERDllExport
#define NDDSUSERDllExport __declspec(dllexport)
#endif

#ifndef NDDS_STANDALONE_TYPE
NDDSUSERDllExport DDS_TypeCode * UnderlayMessage_get_typecode(void); /* Type code */
NDDSUSERDllExport RTIXCdrTypePlugin *UnderlayMessage_get_type_plugin_info(void);
NDDSUSERDllExport RTIXCdrSampleAccessInfo *UnderlayMessage_get_sample_access_info(void);
NDDSUSERDllExport RTIXCdrSampleAccessInfo *UnderlayMessage_get_sample_seq_access_info(void);
#endif

DDS_SEQUENCE(UnderlayMessageSeq, UnderlayMessage);

NDDSUSERDllExport
RTIBool UnderlayMessage_initialize(
    UnderlayMessage* self);

NDDSUSERDllExport
RTIBool UnderlayMessage_initialize_ex(
    UnderlayMessage* self,RTIBool allocatePointers,RTIBool allocateMemory);

NDDSUSERDllExport
RTIBool UnderlayMessage_initialize_w_params(
    UnderlayMessage* self,
    const struct DDS_TypeAllocationParams_t * allocParams);  

NDDSUSERDllExport
RTIBool UnderlayMessage_finalize_w_return(
    UnderlayMessage* self);

NDDSUSERDllExport
void UnderlayMessage_finalize(
    UnderlayMessage* self);

NDDSUSERDllExport
void UnderlayMessage_finalize_ex(
    UnderlayMessage* self,RTIBool deletePointers);

NDDSUSERDllExport
void UnderlayMessage_finalize_w_params(
    UnderlayMessage* self,
    const struct DDS_TypeDeallocationParams_t * deallocParams);

NDDSUSERDllExport
void UnderlayMessage_finalize_optional_members(
    UnderlayMessage* self, RTIBool deletePointers);  

NDDSUSERDllExport
RTIBool UnderlayMessage_copy(
    UnderlayMessage* dst,
    const UnderlayMessage* src);

#if (defined(RTI_WIN32) || defined (RTI_WINCE) || defined(RTI_INTIME)) && defined(NDDS_USER_DLL_EXPORT)
/* If the code is building on Windows, stop exporting symbols.
*/
#undef NDDSUSERDllExport
#define NDDSUSERDllExport
#endif

#ifndef NDDS_STANDALONE_TYPE
namespace rti { 
    namespace xcdr {
        template <>
        struct type_code<UnderlayMessage> {
            static const RTIXCdrTypeCode * get();
        };

    } 
}

#endif

#endif /* UnderlayMessage */

