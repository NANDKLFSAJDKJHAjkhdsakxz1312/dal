/**
*Author: zbf
*Date: 2021/02/06
*Desc: 
*/
#ifndef __GSTONE_PROPERTYQOSPOLICY_H
#define __GSTONE_PROPERTYQOSPOLICY_H

#include <algorithm>
#include <string.h>

#include "core/Property.h"
#include "core/BinaryProperty.h"
#include "gs_dds_def.h"

__GS_DDS4CPP_BEGIN_DECLS

namespace gstone
{
    ///@security-7.2.5,The PropertyQosPolicy applies to the DDS entities(DomainParticipant,DataWriter,DataReader)
    ///To allow configuration of this policy from DDS API,the DDS Security specification extends the definitions of DDS entities,
    ///a new additional memeber "property" of type ProperQosPolicy shall be indicated at DDS entities' QoS,such as DomainParticipantQos,DataWriterQos,DataReaderQos.
    ///The PropertyQosPolicy shall be propagated via DDS discovery,it is used by plugins to check configuration compatibility.
    ///Specifically only the ones with propagate=TRUE are propagated via DDS discovery.
    class GS_DDS4CPP_API PropertyQosPolicy
    {
        public:
            //init interfaces.
            PropertyQosPolicy()
            {}

            PropertyQosPolicy(PropertyQosPolicy &_other)
            :value_(_other.value_)
            ,binary_value_(_other.binary_value_)
            {
            }

            PropertyQosPolicy(const PropertyQosPolicy &_other)
            :value_(_other.value_)
            ,binary_value_(_other.binary_value_)
            {
            }

            PropertyQosPolicy &operator=(const PropertyQosPolicy &_other)
            {
                if(&_other==this)
                {
                    return *this;
                }

                this->value_ = _other.value_;
                this->binary_value_ = _other.binary_value_;

                return *this;
            }

            ~PropertyQosPolicy()
            {}

            PropertySeq& property(){return this->value_;}
            BinaryPropertySeq &binary_property(){return this->binary_value_;}

        public:
            //attributes.
            PropertySeq value_;
            BinaryPropertySeq binary_value_;
    };


    class GS_DDS4CPP_API PropertyPolicyHelper
    {
    public:
        static gstring_t* find_property(PropertyQosPolicy &_property, const gstring_t &_prefix)
        {
            gstring_t *ret=nullptr;
            for(auto &ele:_property.value_)
            {
                if((memcmp(ele.name_.c_str(), _prefix.c_str(), ele.name_.length())==0))
                {
                    ret = &(ele.value_);
                    break;
                }
            }

            return ret;
        }

        static const gstring_t* find_property(const PropertyQosPolicy &_property, const gstring_t &_prefix)
        {
            const gstring_t *ret=nullptr;
            for(auto &ele:_property.value_)
            {
                if((memcmp(ele.name_.c_str(), _prefix.c_str(), ele.name_.length())==0))
                {
                    ret = &(ele.value_);
                    break;
                }
            }

            return ret;
        }


    };
}

__GS_DDS4CPP_END_DECLS

#endif /*__GSTONE_PROPERTYQOSPOLICY_H*/
