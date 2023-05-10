#include "UnderlayMessageTopicDataType.h"
//#include <iostream>

UnderlayMessageTopicDataType::UnderlayMessageTopicDataType() : TopicDataType()
{
	setName("UnderlayMessageTopicDataType");
}
UnderlayMessageTopicDataType::~UnderlayMessageTopicDataType()
{

}
bool UnderlayMessageTopicDataType::serialize(DdsCdr& cdr, void *data, std::shared_ptr<SerializedPayload_t> data_value)
{
	UnderlayMessage* pData = static_cast<UnderlayMessage*>(data);
	pData->serialize(cdr);
/*
	int errorno = 0;
	char buf[1024] = {0};
	cdr.getLastErrorInfo(errorno,buf);
	if (errorno != NO_ERROR)
	{
		std::cout << "cdr serialize fail:" << buf << std::endl;
		return false;
	}
*/
	data_value->length = cdr.getBuf(reinterpret_cast<void**>(&data_value->value));
	return true;
}
bool UnderlayMessageTopicDataType::deserialize(DdsCdr& cdr, std::shared_ptr<SerializedPayload_t> data_value, void *data)
{
	UnderlayMessage* pData = static_cast<UnderlayMessage*>(data);
	cdr.setBuf(reinterpret_cast<void**>(&(data_value->value)), data_value->length);
	pData->deserialize(cdr);
/*
	int errorno = 0;
	char buf[1024] = {0};
	cdr.getLastErrorInfo(errorno,buf);
	if (errorno != NO_ERROR)
	{
		std::cout << "cdr deserialize fail:" << buf << std::endl;
		return false;
	}
*/
	return true;
}
// The func of getKey is non-thread-safe
bool UnderlayMessageTopicDataType::getKey(void* data, InstanceHandle_t* ihandle)
{
	if (!UnderlayMessage::isKeyDefined())
	{
		return false;
	}
	UnderlayMessage* pData = static_cast<UnderlayMessage*>(data);
	unsigned int length;
	char *buf = nullptr;
	pData->serializeKey(&buf,&length);
	if (length > 16)
	{
		gstone::UtilHelper::generate_digest(buf,length,reinterpret_cast<char*>(ihandle->value));
	}
	else
	{
		memcpy(ihandle->value, buf, length);
	}
	if (buf && pData->isKeySerializeByCdr())
	{
		delete buf;
		buf = nullptr;
	}
	return true;
}
bool UnderlayMessageTopicDataType::getKey(std::shared_ptr<SerializedPayload_t> data_value, InstanceHandle_t* ihandle)
{
	if (!UnderlayMessage::isKeyDefined())
	{
		return false;
	}
	UnderlayMessage data;
	DdsCdr cdr;
	deserialize(cdr,data_value,reinterpret_cast<void*>(&data));
	getKey(reinterpret_cast<void*>(&data),ihandle);
	return true;
}
bool UnderlayMessageTopicDataType::initDataPtr(void* data)
{
	if (data == nullptr)
	{
		return false;
	}
	new(data)UnderlayMessage;

	return true;
}
bool UnderlayMessageTopicDataType::isWithKey()
{
	return UnderlayMessage::isKeyDefined();
}
bool UnderlayMessageTopicDataType::isPlainTypes()
{
	return UnderlayMessage::isPlainTypes();
}
void* UnderlayMessageTopicDataType::createDataResource()
{
	UnderlayMessage* pData = new UnderlayMessage;

	return pData;
}
void UnderlayMessageTopicDataType::releaseDataResource(void *data)
{
	if (data == nullptr)
	{
		return;
	}
	UnderlayMessage* pData = reinterpret_cast<UnderlayMessage*>(data);
	delete pData;
	pData = nullptr;
}
