

/*
WARNING: THIS FILE IS AUTO-GENERATED. DO NOT MODIFY.

This file was generated from UnderlayMessage.idl
using RTI Code Generator (rtiddsgen) version 3.1.1.
The rtiddsgen tool is part of the RTI Connext DDS distribution.
For more information, type 'rtiddsgen -help' at a command shell
or consult the Code Generator User's Manual.
*/

#ifndef UnderlayMessagePlugin_1067865118_h
#define UnderlayMessagePlugin_1067865118_h

#include "UnderlayMessage.h"

struct RTICdrStream;

#ifndef pres_typePlugin_h
#include "pres/pres_typePlugin.h"
#endif

#if (defined(RTI_WIN32) || defined (RTI_WINCE) || defined(RTI_INTIME)) && defined(NDDS_USER_DLL_EXPORT)
/* If the code is building on Windows, start exporting symbols.
*/
#undef NDDSUSERDllExport
#define NDDSUSERDllExport __declspec(dllexport)
#endif

extern "C"{

    /* The type used to store keys for instances of type struct
    * AnotherSimple.
    *
    * By default, this type is struct UnderlayMessage
    * itself. However, if for some reason this choice is not practical for your
    * system (e.g. if sizeof(struct UnderlayMessage)
    * is very large), you may redefine this typedef in terms of another type of
    * your choosing. HOWEVER, if you define the KeyHolder type to be something
    * other than struct AnotherSimple, the
    * following restriction applies: the key of struct
    * UnderlayMessage must consist of a
    * single field of your redefined KeyHolder type and that field must be the
    * first field in struct UnderlayMessage.
    */
    typedef  class UnderlayMessage UnderlayMessageKeyHolder;

    #define UnderlayMessagePlugin_get_sample PRESTypePluginDefaultEndpointData_getSample 

    #define UnderlayMessagePlugin_get_buffer PRESTypePluginDefaultEndpointData_getBuffer 
    #define UnderlayMessagePlugin_return_buffer PRESTypePluginDefaultEndpointData_returnBuffer

    #define UnderlayMessagePlugin_get_key PRESTypePluginDefaultEndpointData_getKey 
    #define UnderlayMessagePlugin_return_key PRESTypePluginDefaultEndpointData_returnKey

    #define UnderlayMessagePlugin_create_sample PRESTypePluginDefaultEndpointData_createSample 
    #define UnderlayMessagePlugin_destroy_sample PRESTypePluginDefaultEndpointData_deleteSample 

    /* --------------------------------------------------------------------------------------
    Support functions:
    * -------------------------------------------------------------------------------------- */

    NDDSUSERDllExport extern UnderlayMessage*
    UnderlayMessagePluginSupport_create_data_w_params(
        const struct DDS_TypeAllocationParams_t * alloc_params);

    NDDSUSERDllExport extern UnderlayMessage*
    UnderlayMessagePluginSupport_create_data_ex(RTIBool allocate_pointers);

    NDDSUSERDllExport extern UnderlayMessage*
    UnderlayMessagePluginSupport_create_data(void);

    NDDSUSERDllExport extern RTIBool 
    UnderlayMessagePluginSupport_copy_data(
        UnderlayMessage *out,
        const UnderlayMessage *in);

    NDDSUSERDllExport extern void 
    UnderlayMessagePluginSupport_destroy_data_w_params(
        UnderlayMessage *sample,
        const struct DDS_TypeDeallocationParams_t * dealloc_params);

    NDDSUSERDllExport extern void 
    UnderlayMessagePluginSupport_destroy_data_ex(
        UnderlayMessage *sample,RTIBool deallocate_pointers);

    NDDSUSERDllExport extern void 
    UnderlayMessagePluginSupport_destroy_data(
        UnderlayMessage *sample);

    NDDSUSERDllExport extern void 
    UnderlayMessagePluginSupport_print_data(
        const UnderlayMessage *sample,
        const char *desc,
        unsigned int indent);

    NDDSUSERDllExport extern UnderlayMessage*
    UnderlayMessagePluginSupport_create_key_ex(RTIBool allocate_pointers);

    NDDSUSERDllExport extern UnderlayMessage*
    UnderlayMessagePluginSupport_create_key(void);

    NDDSUSERDllExport extern void 
    UnderlayMessagePluginSupport_destroy_key_ex(
        UnderlayMessageKeyHolder *key,RTIBool deallocate_pointers);

    NDDSUSERDllExport extern void 
    UnderlayMessagePluginSupport_destroy_key(
        UnderlayMessageKeyHolder *key);

    /* ----------------------------------------------------------------------------
    Callback functions:
    * ---------------------------------------------------------------------------- */

    NDDSUSERDllExport extern PRESTypePluginParticipantData 
    UnderlayMessagePlugin_on_participant_attached(
        void *registration_data, 
        const struct PRESTypePluginParticipantInfo *participant_info,
        RTIBool top_level_registration, 
        void *container_plugin_context,
        RTICdrTypeCode *typeCode);

    NDDSUSERDllExport extern void 
    UnderlayMessagePlugin_on_participant_detached(
        PRESTypePluginParticipantData participant_data);

    NDDSUSERDllExport extern PRESTypePluginEndpointData 
    UnderlayMessagePlugin_on_endpoint_attached(
        PRESTypePluginParticipantData participant_data,
        const struct PRESTypePluginEndpointInfo *endpoint_info,
        RTIBool top_level_registration, 
        void *container_plugin_context);

    NDDSUSERDllExport extern void 
    UnderlayMessagePlugin_on_endpoint_detached(
        PRESTypePluginEndpointData endpoint_data);

    NDDSUSERDllExport extern void    
    UnderlayMessagePlugin_return_sample(
        PRESTypePluginEndpointData endpoint_data,
        UnderlayMessage *sample,
        void *handle);    

    NDDSUSERDllExport extern RTIBool 
    UnderlayMessagePlugin_copy_sample(
        PRESTypePluginEndpointData endpoint_data,
        UnderlayMessage *out,
        const UnderlayMessage *in);

    /* ----------------------------------------------------------------------------
    (De)Serialize functions:
    * ------------------------------------------------------------------------- */

    NDDSUSERDllExport extern RTIBool
    UnderlayMessagePlugin_serialize_to_cdr_buffer(
        char * buffer,
        unsigned int * length,
        const UnderlayMessage *sample); 

    NDDSUSERDllExport extern RTIBool
    UnderlayMessagePlugin_serialize_to_cdr_buffer_ex(
        char *buffer,
        unsigned int *length,
        const UnderlayMessage *sample,
        DDS_DataRepresentationId_t representation);

    NDDSUSERDllExport extern RTIBool
    UnderlayMessagePlugin_deserialize_from_cdr_buffer(
        UnderlayMessage *sample,
        const char * buffer,
        unsigned int length);    
    #ifndef NDDS_STANDALONE_TYPE
    NDDSUSERDllExport extern DDS_ReturnCode_t
    UnderlayMessagePlugin_data_to_string(
        const UnderlayMessage *sample,
        char *str,
        DDS_UnsignedLong *str_size, 
        const struct DDS_PrintFormatProperty *property);    
    #endif

    NDDSUSERDllExport extern unsigned int 
    UnderlayMessagePlugin_get_serialized_sample_max_size(
        PRESTypePluginEndpointData endpoint_data,
        RTIBool include_encapsulation,
        RTIEncapsulationId encapsulation_id,
        unsigned int current_alignment);

    /* --------------------------------------------------------------------------------------
    Key Management functions:
    * -------------------------------------------------------------------------------------- */
    NDDSUSERDllExport extern PRESTypePluginKeyKind 
    UnderlayMessagePlugin_get_key_kind(void);

    NDDSUSERDllExport extern unsigned int 
    UnderlayMessagePlugin_get_serialized_key_max_size(
        PRESTypePluginEndpointData endpoint_data,
        RTIBool include_encapsulation,
        RTIEncapsulationId encapsulation_id,
        unsigned int current_alignment);

    NDDSUSERDllExport extern unsigned int 
    UnderlayMessagePlugin_get_serialized_key_max_size_for_keyhash(
        PRESTypePluginEndpointData endpoint_data,
        RTIEncapsulationId encapsulation_id,
        unsigned int current_alignment);

    NDDSUSERDllExport extern RTIBool 
    UnderlayMessagePlugin_deserialize_key(
        PRESTypePluginEndpointData endpoint_data,
        UnderlayMessage ** sample,
        RTIBool * drop_sample,
        struct RTICdrStream *stream,
        RTIBool deserialize_encapsulation,
        RTIBool deserialize_key,
        void *endpoint_plugin_qos);

    NDDSUSERDllExport extern RTIBool 
    UnderlayMessagePlugin_instance_to_key(
        PRESTypePluginEndpointData endpoint_data,
        UnderlayMessageKeyHolder *key, 
        const UnderlayMessage *instance);

    NDDSUSERDllExport extern RTIBool 
    UnderlayMessagePlugin_key_to_instance(
        PRESTypePluginEndpointData endpoint_data,
        UnderlayMessage *instance, 
        const UnderlayMessageKeyHolder *key);

    NDDSUSERDllExport extern RTIBool 
    UnderlayMessagePlugin_serialized_sample_to_keyhash(
        PRESTypePluginEndpointData endpoint_data,
        struct RTICdrStream *stream, 
        DDS_KeyHash_t *keyhash,
        RTIBool deserialize_encapsulation,
        void *endpoint_plugin_qos); 

    NDDSUSERDllExport extern
    struct RTIXCdrInterpreterPrograms * UnderlayMessagePlugin_get_programs(void);

    /* Plugin Functions */
    NDDSUSERDllExport extern struct PRESTypePlugin*
    UnderlayMessagePlugin_new(void);

    NDDSUSERDllExport extern void
    UnderlayMessagePlugin_delete(struct PRESTypePlugin *);

}

#if (defined(RTI_WIN32) || defined (RTI_WINCE) || defined(RTI_INTIME)) && defined(NDDS_USER_DLL_EXPORT)
/* If the code is building on Windows, stop exporting symbols.
*/
#undef NDDSUSERDllExport
#define NDDSUSERDllExport
#endif

#endif /* UnderlayMessagePlugin_1067865118_h */

