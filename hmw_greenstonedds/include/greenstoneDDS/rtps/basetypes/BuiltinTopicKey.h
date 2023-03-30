#ifndef __BUILTINTOPICKEY_H__
#define __BUILTINTOPICKEY_H__

#include "rtps/basetypes/OsTypes.h"
#include <string.h>

typedef unsigned long BuiltinEndpointQos_t;
typedef class BuiltinTopicKey 
{ 	
public:
	octet value[16];  

	BuiltinTopicKey() 
	{
		memset(value, 0, sizeof value);
	}

	BuiltinTopicKey& operator=(const BuiltinTopicKey& key)
	{
		if (this != &key)
			memcpy(value, key.value, sizeof value);
		return *this;
	}

	BuiltinTopicKey(const BuiltinTopicKey& key)
	{
		memcpy(value, key.value, sizeof value);
	}
}BuiltinTopicKey_t;
#endif