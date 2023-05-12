#include "UnderlayMessage.h"
#include <iostream>

UnderlayMessage::UnderlayMessage()
{
	m_timestamp = 0;
	m_seq = 0;
	m_seq_num = 0;

	m_payloadHeader.representation_identifier[0] = 1;
	m_payloadHeader.representation_identifier[1] = 0;
	m_payloadHeader.representation_options[0] = 0;
	m_payloadHeader.representation_options[1] = 0;
}
UnderlayMessage::~UnderlayMessage()
{
}
UnderlayMessage::UnderlayMessage(const UnderlayMessage &x)
{
	m_timestamp = x.m_timestamp;
	m_seq = x.m_seq;
	m_data = x.m_data;
	m_datatype = x.m_datatype;
	m_seq_num = x.m_seq_num;
	m_sender_id = x.m_sender_id;
	m_spare_id = x.m_spare_id;

	m_payloadHeader = x.m_payloadHeader;
}
UnderlayMessage::UnderlayMessage(UnderlayMessage &&x)
{
	m_timestamp = x.m_timestamp;
	m_seq = x.m_seq;
	m_data = std::move(x.m_data);
	m_datatype = std::move(x.m_datatype);
	m_seq_num = x.m_seq_num;
	m_sender_id = std::move(x.m_sender_id);
	m_spare_id = std::move(x.m_spare_id);

	m_payloadHeader = x.m_payloadHeader;
}
UnderlayMessage& UnderlayMessage::operator=(const UnderlayMessage &x)
{
	m_payloadHeader = x.m_payloadHeader;

	m_timestamp = x.m_timestamp;
	m_seq = x.m_seq;
	m_data = x.m_data;
	m_datatype = x.m_datatype;
	m_seq_num = x.m_seq_num;
	m_sender_id = x.m_sender_id;
	m_spare_id = x.m_spare_id;
	return *this;

}
UnderlayMessage& UnderlayMessage::operator=(UnderlayMessage &&x)
{
	m_payloadHeader = x.m_payloadHeader;
	m_timestamp = x.m_timestamp;
	m_seq = x.m_seq;
	m_data = std::move(x.m_data);
	m_datatype = std::move(x.m_datatype);
	m_seq_num = x.m_seq_num;
	m_sender_id = std::move(x.m_sender_id);
	m_spare_id = std::move(x.m_spare_id);
	return *this;

}

DdsCdr& UnderlayMessage::serialize(DdsCdr &cdr) const
{
	cdr.serialize(m_timestamp);
	cdr.serialize(m_seq);
	cdr.serialize(m_data);
	cdr.serialize(m_datatype);
	cdr.serialize(m_seq_num);
	cdr.serialize(m_sender_id);
	cdr.serialize(m_spare_id);

	return cdr;
}
DdsCdr& UnderlayMessage::deserialize(DdsCdr &cdr)
{
	cdr.deserialize(m_timestamp);
	cdr.deserialize(m_seq);
	cdr.deserialize(m_data);
	cdr.deserialize(m_datatype);
	cdr.deserialize(m_seq_num);
	cdr.deserialize(m_sender_id);
	cdr.deserialize(m_spare_id);

	return cdr;
}
bool UnderlayMessage::isKeyDefined()
{
	return false;

}
void UnderlayMessage::serializeKey(DdsCdr &cdr) const
{

}
void UnderlayMessage::serializeKey(char **buf,unsigned int *len)
{

}
bool UnderlayMessage::isKeySerializeByCdr()
{
	return false;

}
bool UnderlayMessage::isPlainTypes()
{
	return false;
}
void UnderlayMessage::timestamp(int32_t _timestamp)
{
	m_timestamp = _timestamp;
}
int32_t UnderlayMessage::timestamp() const
{
	return m_timestamp;
}
int32_t& UnderlayMessage::timestamp()
{
	return m_timestamp;
}

void UnderlayMessage::seq(int32_t _seq)
{
	m_seq = _seq;
}
int32_t UnderlayMessage::seq() const
{
	return m_seq;
}
int32_t& UnderlayMessage::seq()
{
	return m_seq;
}

void UnderlayMessage::data(const std::vector<uint8_t> &_data)
{
	m_data = _data;
}
void UnderlayMessage::data(std::vector<uint8_t> &&_data)
{
	m_data = std::move(_data);
}
const std::vector<uint8_t>& UnderlayMessage::data() const
{
	return m_data;
}
std::vector<uint8_t>& UnderlayMessage::data()
{
	return m_data;
}

void UnderlayMessage::datatype(const std::vector<uint8_t> &_datatype)
{
	m_datatype = _datatype;
}
void UnderlayMessage::datatype(std::vector<uint8_t> &&_datatype)
{
	m_datatype = std::move(_datatype);
}
const std::vector<uint8_t>& UnderlayMessage::datatype() const
{
	return m_datatype;
}
std::vector<uint8_t>& UnderlayMessage::datatype()
{
	return m_datatype;
}

void UnderlayMessage::seq_num(uint64_t _seq_num)
{
	m_seq_num = _seq_num;
}
uint64_t UnderlayMessage::seq_num() const
{
	return m_seq_num;
}
uint64_t& UnderlayMessage::seq_num()
{
	return m_seq_num;
}

void UnderlayMessage::sender_id(const std::vector<uint8_t> &_sender_id)
{
	m_sender_id = _sender_id;
}
void UnderlayMessage::sender_id(std::vector<uint8_t> &&_sender_id)
{
	m_sender_id = std::move(_sender_id);
}
const std::vector<uint8_t>& UnderlayMessage::sender_id() const
{
	return m_sender_id;
}
std::vector<uint8_t>& UnderlayMessage::sender_id()
{
	return m_sender_id;
}

void UnderlayMessage::spare_id(const std::vector<uint8_t> &_spare_id)
{
	m_spare_id = _spare_id;
}
void UnderlayMessage::spare_id(std::vector<uint8_t> &&_spare_id)
{
	m_spare_id = std::move(_spare_id);
}
const std::vector<uint8_t>& UnderlayMessage::spare_id() const
{
	return m_spare_id;
}
std::vector<uint8_t>& UnderlayMessage::spare_id()
{
	return m_spare_id;
}

