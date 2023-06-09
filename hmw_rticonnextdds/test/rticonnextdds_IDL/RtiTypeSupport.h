#ifndef _HMW_RTI_TYPE_SUPPORT_
#define _HMW_RTI_TYPE_SUPPORT_

#include "hello_world.h"
#include "hello_worldSupport.h"
#include "hello_worldPlugin.h"

typedef const char*(rti_get_type_name_impl_test)();
typedef DDS_ReturnCode_t(rti_register_type_impl_test)(DDSDomainParticipant*, const char*);
typedef DDS_ReturnCode_t(rti_unregister_type_impl_test)(DDSDomainParticipant*, const char*);

struct Rti_TypeSupport_Impl_S_Test {
    rti_get_type_name_impl_test* rti_get_type_name_ = HelloWorldTypeSupport::get_type_name;
    rti_register_type_impl_test* rti_register_type_ = HelloWorldTypeSupport::register_type;
    rti_unregister_type_impl_test* rti_unregister_type_ = HelloWorldTypeSupport::unregister_type;
};

extern struct Rti_TypeSupport_Impl_S_Test *rti_hello_type_support = new Rti_TypeSupport_Impl_S_Test;

#endif // _HMW_RTI_TYPE_SUPPORT_