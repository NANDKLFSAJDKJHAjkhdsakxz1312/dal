/**
*Author: zbf
*Date: 2020/12/23
*Desc: 
*/
#ifndef __GSTONE_TOPICDATATYPE_API_H
#define __GSTONE_TOPICDATATYPE_API_H

#include <string>

#include "DdsCdr.h"
#include "InstanceHandle.h"
#include "SerializedPayload.h"
#include "gs_dds_def.h"
#include "core/TypeSupport.h"

// dynamic type
#include "xtypes/DynamicTypeBuilderFactory.h"
#include "xtypes/DynamicTypeBuilder.h"
#include "xtypes/DynamicData.h"
#include "xtypes/DynamicDataFactory.h"
#include "xtypes/DynamicTypeMember.h"

__GS_DDS4CPP_BEGIN_DECLS

class GS_DDS4CPP_API TopicDataType : public dds::core::TypeSupport
{
public:
	TopicDataType():is_static_type_(true){}

	virtual ~TopicDataType() {}

	virtual bool serialize(DdsCdr& cdr, void *data, std::shared_ptr<SerializedPayload_t> data_value) = 0;

	virtual bool deserialize(DdsCdr& cdr, std::shared_ptr<SerializedPayload_t> data_value, void *data) = 0;

	virtual bool serializeKey(DdsCdr& cdr, void *data, std::shared_ptr<SerializedPayload_t> data_value)
	{
		return true;
	}

	virtual bool getKey(void* data, DDS::InstanceHandle_t* ihandle)
	{
		return true;
	}

	virtual bool getKey(std::shared_ptr<SerializedPayload_t> data_value, DDS::InstanceHandle_t* ihandle)
	{
		return true;
	}

	virtual bool initDataPtr(void* data)
	{
		return true;
	}

	virtual uint32_t getCdrSerializedSize(void* data)
	{
		return 0;
	}

	virtual bool isWithKey() 
	{
		return true;
	}

	virtual bool isPlainTypes()
	{
		return true;
	}

	virtual void* createDataResource()
	{
		return nullptr;
	}

	virtual void releaseDataResource(void *data)
	{
	}

	void setName(const char* name)
	{
		m_sTopicDataTypeName = std::string(name);
	}

	const char* getName() const
	{
		return m_sTopicDataTypeName.c_str();
	}

	DDS::ReturnCode_t register_type(dds::domain::DomainParticipant_ptr participant,std::string& type_name) override
	{
		if (type_name.empty())
			return participant->registerType(this);
		else if (type_name == get_type_name())
			return participant->registerType(this);
		else if (type_name != get_type_name())
		{
			this->setName(type_name.c_str());
			return participant->registerType(this);
		}
		else
			return DDS::RETCODE_BAD_PARAMETER;
	}

	std::string get_type_name() override
	{
		return this->m_sTopicDataTypeName;
	}

	bool isStaticType() const
	{
		return is_static_type_;
	}

    virtual dds::xtypes::DynamicType_ptr getDynamicType()
	{
		return dynamicTypePtr;
	}

protected:
	bool is_static_type_;
	
private:
    dds::xtypes::DynamicType_ptr dynamicTypePtr;
	std::string m_sTopicDataTypeName;
};

__GS_DDS4CPP_END_DECLS

#endif /*__GSTONE_TOPICDATATYPE_API_H*/
