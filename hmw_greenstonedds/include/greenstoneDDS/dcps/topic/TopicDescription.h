/**
*Author: zz
*Date: 2020/12/13
*Desc: 
*/
#ifndef __GSTONE_TOPICDESCRIPTION_API_H
#define __GSTONE_TOPICDESCRIPTION_API_H

#include <string>
#include "gs_dds_def.h"

__GS_DDS4CPP_BEGIN_DECLS

namespace gstone
{
    namespace domain
    {
        class DomainParticipantDelegate;
        typedef DomainParticipantDelegate* DomainParticipantDelegate_ptr;
    }
}

namespace dds
{
namespace topic
{
    class GS_DDS4CPP_API TopicDescription
    {
        public:
			TopicDescription();
            virtual ~TopicDescription();
            virtual const gstone::domain::DomainParticipantDelegate_ptr get_participant();
            std::string get_type_name();
            std::string get_name();
			void set_name(std::string _name);
			void set_type_name(std::string _type_name);
        protected:
            std::string name;
            std::string type_name;
    };
}
}

__GS_DDS4CPP_END_DECLS

#endif /*__GSTONE_TOPICDESCRIPTION_API_H*/
