#ifndef __DYNAMIC_TOPICDATATYPE_H__
#define __DYNAMIC_TOPICDATATYPE_H__

#include "rtps/TopicDataType.h"
#include "DynamicType.h"
#include "rtps/UtilHelper.h"

namespace dds{
namespace xtypes{

class GS_DDS4CPP_API  DynamicTopicDataType: public TopicDataType
{
public:
	using InstanceHandle_t = DDS::InstanceHandle_t;
public:
    DynamicTopicDataType();
    
	DynamicTopicDataType(DynamicType_ptr type);

	bool isWithKey();

	bool getKey(void* data, InstanceHandle_t* ihandle);

	bool getKey(std::shared_ptr<SerializedPayload_t> data_value, InstanceHandle_t* ihandle);

	inline void set_dynamic_type(DynamicType_ptr type)
	{
		dynamic_type_ = type;
	}

	inline DynamicType_ptr get_dynamic_type()
	{
		return dynamic_type_;
	}

    bool serialize(DdsCdr& cdr, void *data, std::shared_ptr<SerializedPayload_t> data_value)override;
	
	bool deserialize(DdsCdr& cdr, std::shared_ptr<SerializedPayload_t> data_value, void *data)override;
    
private:
    DynamicType_ptr dynamic_type_;
};

}
}

#endif
