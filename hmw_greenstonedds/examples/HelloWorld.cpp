#include "HelloWorld.h"
#include <iostream>

HelloWorld::HelloWorld()
{
	m_id = 0;
	m_index = 0;

	m_payloadHeader.representation_identifier[0] = 1;
	m_payloadHeader.representation_identifier[1] = 0;
	m_payloadHeader.representation_options[0] = 0;
	m_payloadHeader.representation_options[1] = 0;
}
HelloWorld::~HelloWorld()
{
}
HelloWorld::HelloWorld(const HelloWorld &x)
{
	m_id = x.m_id;
	m_index = x.m_index;
	m_message = x.m_message;

	m_payloadHeader = x.m_payloadHeader;
}
HelloWorld::HelloWorld(HelloWorld &&x)
{
	m_id = x.m_id;
	m_index = x.m_index;
	m_message = std::move(x.m_message);

	m_payloadHeader = x.m_payloadHeader;
}
HelloWorld& HelloWorld::operator=(const HelloWorld &x)
{
	m_payloadHeader = x.m_payloadHeader;

	m_id = x.m_id;
	m_index = x.m_index;
	m_message = x.m_message;
	return *this;

}
HelloWorld& HelloWorld::operator=(HelloWorld &&x)
{
	m_payloadHeader = x.m_payloadHeader;
	m_id = x.m_id;
	m_index = x.m_index;
	m_message = std::move(x.m_message);
	return *this;

}

DdsCdr& HelloWorld::serialize(DdsCdr &cdr) const
{
	cdr.serialize(m_id);
	cdr.serialize(m_index);
	cdr.serialize(m_message);

	return cdr;
}
DdsCdr& HelloWorld::deserialize(DdsCdr &cdr)
{
	cdr.deserialize(m_id);
	cdr.deserialize(m_index);
	cdr.deserialize(m_message);

	return cdr;
}
bool HelloWorld::isKeyDefined()
{
	return true;

}
void HelloWorld::serializeKey(DdsCdr &cdr) const
{
	cdr.serialize(m_id);

}
void HelloWorld::serializeKey(char **buf,unsigned int *len)
{
	if(isKeySerializeByCdr())
	{
		DdsCdr cdr;
		cdr.init(m_payloadHeader);
		serializeKey(cdr);
		*len = cdr.getBuf(reinterpret_cast<void**>(buf));
	}
	else
	{
		*buf = reinterpret_cast<char*>(&m_id);
		*len = sizeof(uint16_t);
	}

}
bool HelloWorld::isKeySerializeByCdr()
{
	return false;

}
bool HelloWorld::isPlainTypes()
{
	return false;
}
void HelloWorld::id(uint16_t _id)
{
	m_id = _id;
}
uint16_t HelloWorld::id() const
{
	return m_id;
}
uint16_t& HelloWorld::id()
{
	return m_id;
}

void HelloWorld::index(uint32_t _index)
{
	m_index = _index;
}
uint32_t HelloWorld::index() const
{
	return m_index;
}
uint32_t& HelloWorld::index()
{
	return m_index;
}

void HelloWorld::message(const std::string &_message)
{
	m_message = _message;
}
void HelloWorld::message(std::string &&_message)
{
	m_message = std::move(_message);
}
const std::string& HelloWorld::message() const
{
	return m_message;
}
std::string& HelloWorld::message()
{
	return m_message;
}

