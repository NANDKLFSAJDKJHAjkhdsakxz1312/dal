/**
*Author: zz
*Date: 2020/12/13
*Desc: 
*/
#ifndef __GSTONE_TYPESUPPORT_API_H
#define __GSTONE_TYPESUPPORT_API_H

#include "dds_base_type.h"
#include "../domain/DomainParticipant.h"
#include "gs_dds_def.h"

// namespace dds
// {
//     namespace domain
//         {
//             class DomainParticipant;
//             typedef DomainParticipant* DomainParticipant_ptr;
//         }
// }


__GS_DDS4CPP_BEGIN_DECLS

namespace dds
{
namespace core
{
    class GS_DDS4CPP_API TypeSupport
    {
        public:
            virtual DDS::ReturnCode_t register_type(dds::domain::DomainParticipant_ptr _participant,std::string &_type_name)=0;
            virtual std::string get_type_name()=0;
        protected:
            virtual ~TypeSupport(){}
    };
}
}

__GS_DDS4CPP_END_DECLS

#endif /*__GSTONE_TYPESUPPORT_API_H*/
