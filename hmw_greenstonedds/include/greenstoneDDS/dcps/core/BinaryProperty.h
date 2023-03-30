/**
*Author: zbf
*Date: 2020/12/11
*Desc: 
*/
#ifndef __GSTONE_BINARYPROPERTY_H
#define __GSTONE_BINARYPROPERTY_H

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

class GS_DDS4CPP_API BinaryProperty
{
    public:
        //init
        BinaryProperty(const gstring_t &_name="", gbool_t _propagate=false)
        :name_(_name),propagate_(_propagate)
        {
        }

        BinaryProperty(const gstring_t &_name, const gchar_t *_data, const gint32_t &_len, gbool_t _propagate=true)
        :name_(_name),propagate_(_propagate)
        {
            this->value((guint8_t*)_data, _len);
        }

        BinaryProperty(const gstring_t &_name, const guint8_t *_data, const gint32_t &_len, gbool_t _propagate=true)
        :name_(_name),propagate_(_propagate)
        {
            this->value(_data,_len);
        }

        BinaryProperty(const gstring_t &_name, const gstring_t &_data, gbool_t _propagate=true)
        :name_(_name),propagate_(_propagate)
        {
            this->value_.assign(_data.begin(),_data.end());
        }

        BinaryProperty(const gstring_t &_name, const std::vector<guint8_t> &_data, gbool_t _propagate=true)
        :name_(_name),propagate_(_propagate)
        {
            this->value_.assign(_data.begin(), _data.end());
        }
    
    public:
        //@set value
        gvoid_t value(const guint8_t *_data, const gint32_t &_len)
        {
            this->value_.assign(_data, _data+_len);
        }

    public:
        //serialize
        virtual DdsCdr& serialize(DdsCdr& _cdr) const;
	    virtual DdsCdr& deserialize(DdsCdr& _cdr);

    public:
        //attributes
        gstring_t name_;
        std::vector<sec_octet_t> value_;
        gbool_t propagate_;

};

typedef std::vector<sec_octet_t> BinaryProperty_value_t;
typedef std::vector<BinaryProperty> BinaryPropertySeq;

}

__GS_DDS4CPP_END_DECLS

#endif /*__GSTONE_BINARYPROPERTY_H*/
