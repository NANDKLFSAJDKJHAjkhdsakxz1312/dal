#ifndef __UNDERLAYMESSAGE_H__
#define __UNDERLAYMESSAGE_H__

#include <stdint.h>
#include <vector>
#include <array>
#include <map>
#include <string>
#include "UserDefineInterface.h"


class UnderlayMessage : public UserDefineInterface
{
public:
	UnderlayMessage();
	~UnderlayMessage();
	UnderlayMessage(const UnderlayMessage &x);
	UnderlayMessage(UnderlayMessage &&x);
	UnderlayMessage& operator=(const UnderlayMessage &x);
	UnderlayMessage& operator=(UnderlayMessage &&x);

	DdsCdr& serialize(DdsCdr &cdr) const;
	DdsCdr& deserialize(DdsCdr &cdr);

	static bool isKeyDefined();
	void serializeKey(DdsCdr &cdr) const;

	void serializeKey(char **buf,unsigned int *len);
	bool isKeySerializeByCdr();
	static bool isPlainTypes();


	void timestamp(int32_t _timestamp);
	int32_t timestamp() const;
	int32_t& timestamp();

	void seq(int32_t _seq);
	int32_t seq() const;
	int32_t& seq();

	void data(const std::vector<uint8_t> &_data);
	void data(std::vector<uint8_t> &&_data);
	const std::vector<uint8_t>& data() const;
	std::vector<uint8_t>& data();

	void datatype(const std::vector<uint8_t> &_datatype);
	void datatype(std::vector<uint8_t> &&_datatype);
	const std::vector<uint8_t>& datatype() const;
	std::vector<uint8_t>& datatype();

	void seq_num(uint64_t _seq_num);
	uint64_t seq_num() const;
	uint64_t& seq_num();

	void sender_id(const std::vector<uint8_t> &_sender_id);
	void sender_id(std::vector<uint8_t> &&_sender_id);
	const std::vector<uint8_t>& sender_id() const;
	std::vector<uint8_t>& sender_id();

	void spare_id(const std::vector<uint8_t> &_spare_id);
	void spare_id(std::vector<uint8_t> &&_spare_id);
	const std::vector<uint8_t>& spare_id() const;
	std::vector<uint8_t>& spare_id();



private:
	int32_t m_timestamp;
	int32_t m_seq;
	std::vector<uint8_t> m_data;
	std::vector<uint8_t> m_datatype;
	uint64_t m_seq_num;
	std::vector<uint8_t> m_sender_id;
	std::vector<uint8_t> m_spare_id;

	SerializedPayloadHeader m_payloadHeader;
};


#endif