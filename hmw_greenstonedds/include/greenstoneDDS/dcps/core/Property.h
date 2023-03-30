/**
*Author: zbf
*Date: 2020/12/11
*Desc: 
*/
#ifndef __GSTONE_PROPERTY_H
#define __GSTONE_PROPERTY_H

#include <string>
#include <vector>
//include the os type
#include "../dcps_os_type.h"
#include "gs_dds_def.h"
//#include "rtps/DdsCdr.h"

__GS_DDS4CPP_BEGIN_DECLS

class DdsCdr;

namespace gstone
{

class GS_DDS4CPP_API Property
{
    public:
        //init
        Property(const gstring_t &_name="", const gstring_t &_value="", const gbool_t &_propagate=false)
        :name_(_name),value_(_value),propagate_(_propagate)
        {
        }

        Property(const gstring_t &_name, const guint8_t* _data, const gint32_t &_len, gbool_t _propagate=true)
        :name_(_name),propagate_(_propagate)
        {
            this->value_.assign(_data,_data+_len);
        }

    public:
        //serialize
        virtual DdsCdr& serialize(DdsCdr& _cdr) const;
	    virtual DdsCdr& deserialize(DdsCdr& _cdr);

    public:
        //attributes.
        gstring_t name_;
        gstring_t value_;
        gbool_t propagate_;
}; 


typedef std::vector<Property> PropertySeq;
typedef  gstring_t Property_value_t;

}

__GS_DDS4CPP_END_DECLS

#endif /*__GSTONE_PROPERTY_H*/
