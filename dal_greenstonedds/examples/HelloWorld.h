#ifndef __HELLOWORLD_H__
#define __HELLOWORLD_H__

#include <stdint.h>
#include <vector>
#include <array>
#include <map>
#include <string>
#include "UserDefineInterface.h"


class HelloWorld : public UserDefineInterface
{
public:
	HelloWorld();
	~HelloWorld();
	HelloWorld(const HelloWorld &x);
	HelloWorld(HelloWorld &&x);
	HelloWorld& operator=(const HelloWorld &x);
	HelloWorld& operator=(HelloWorld &&x);

	DdsCdr& serialize(DdsCdr &cdr) const;
	DdsCdr& deserialize(DdsCdr &cdr);

	static bool isKeyDefined();
	void serializeKey(DdsCdr &cdr) const;

	void serializeKey(char **buf,unsigned int *len);
	bool isKeySerializeByCdr();
	static bool isPlainTypes();


	void id(uint16_t _id);
	uint16_t id() const;
	uint16_t& id();

	void index(uint32_t _index);
	uint32_t index() const;
	uint32_t& index();

	void message(const std::string &_message);
	void message(std::string &&_message);
	const std::string& message() const;
	std::string& message();



private:
	uint16_t m_id;
	uint32_t m_index;
	std::string m_message;

	SerializedPayloadHeader m_payloadHeader;
};


#endif