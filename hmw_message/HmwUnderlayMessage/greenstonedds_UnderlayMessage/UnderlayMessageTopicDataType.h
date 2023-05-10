#ifndef __UNDERLAYMESSAGETOPICDATATYPE_H__
#define __UNDERLAYMESSAGETOPICDATATYPE_H__

#include "TopicDataType.h"
#include "UtilHelper.h"

#include "UnderlayMessage.h"

class UnderlayMessageTopicDataType : public TopicDataType
{
public:
	using InstanceHandle_t = DDS::InstanceHandle_t;

	UnderlayMessageTopicDataType();
	virtual ~UnderlayMessageTopicDataType();

	bool serialize(DdsCdr& cdr, void *data, std::shared_ptr<SerializedPayload_t> data_value);
	bool deserialize(DdsCdr& cdr, std::shared_ptr<SerializedPayload_t> data_value, void* data);

	// The func of getKey is non-thread-safe
	bool getKey(void* data, InstanceHandle_t* ihandle);
	bool getKey(std::shared_ptr<SerializedPayload_t> data_value, InstanceHandle_t* ihandle);
	bool initDataPtr(void* data);
	bool isWithKey();
	bool isPlainTypes();
	void* createDataResource();
	void releaseDataResource(void *data);

};

#endif