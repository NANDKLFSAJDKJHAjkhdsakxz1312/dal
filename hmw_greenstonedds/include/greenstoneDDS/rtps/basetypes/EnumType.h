/**
*Author: zbf
*Date: 2020/12/23
*Desc: 
*/
#ifndef __GSTONE_ENUMTYPE_API_H
#define __GSTONE_ENUMTYPE_API_H

#include "OsTypes.h"

typedef enum TopicKind
{
	NO_KEY = 0,
	WITH_KEY
}TopicKind_t;

typedef enum ChangeKind
{
	ALIVE = 0,
	ALIVE_FILTERED,
	NOT_ALIVE_DISPOSED,
	NOT_ALIVE_UNREGISTERED
}ChangeKind_t;

typedef enum ReliabilityKind 
{
	BEST_EFFORT = 0,
	RELIABLE
}ReliabilityKind_t;

enum SubmessageKind : UINT8_T
{
	UNKNOW = 0x00,/*self defined*/
	PAD = 0x01, /* Pad */
	ACKNACK = 0x06, /* AckNack */
	HEARTBEAT = 0x07, /* Heartbeat */
	GAP = 0x08, /* Gap */
	INFO_TS = 0x09, /* InfoTimestamp */
	INFO_SRC = 0x0c, /* InfoSource */
	INFO_REPLY_IP4 = 0x0d, /* InfoReplyIp4 */
	INFO_DST = 0x0e, /* InfoDestination */
	INFO_REPLY = 0x0f, /* InfoReply */
	NACK_FRAG = 0x12, /* NackFrag */
	HEARTBEAT_FRAG = 0x13, /* HeartbeatFrag */
	DATA = 0x15, /* Data */
	DATA_FRAG = 0x16 /* DataFrag */
};

typedef enum ChangeForReaderStatusKind 
{
	UNSENT = 0, 
	UNACKNOWLEDGED,
	REQUESTED, 
	ACKNOWLEDGED,
	UNDERWAY
}ChangeForReaderStatusKind_t;

typedef enum ChangeFromWriterStatusKind
{
	LOST = 0,
	MISSING,
	RECEIVED,
	UNKNOWN
}ChangeFromWriterStatusKind_t;

typedef enum ReaderKind
{
	STATELESS_READER = 0,
	STATEFUL_READER
}ReaderKind_t;

typedef enum StatelessWriterStatus 
{
	BESTEFFORT_STATELESSW_INITIAL = 0,
	BESTEFFORT_STATELESSW_IDLE,
	BESTEFFORT_STATELESSW_PUSHING,
	BESTEFFORT_STATELESSW_ANYSTATE,
	BESTEFFORT_STATELESSW_FINAL,
	RELIABLE_STATELESSW_INITIAL,
	RELIABLE_STATELESSW_ANNOUNCING,
	RELIABLE_STATELESSW_PUSHING,
	RELIABLE_STATELESSW_WAITING,
	RELIABLE_STATELESSW_MUSTREPAIR,
	RELIABLE_STATELESSW_REPAIRING,
	RELIABLE_STATELESSW_ANYSTATE
}StatelessWriterStatus_t;

typedef  enum WriterAsyncType : UINT8_T
{
	AsyncOldType = 0,
	AsyncNewType = 1
}WriterAsyncType_t;

typedef enum EntityIdKind
{
	K_UNKNOWN = 0x00,
	K_UNKNOWN_BUILT_IN = 0xc0,
	K_PARTICIPANT = 0xc1,
	K_WRITER_WITH_KEY = 0x02,
	K_WRITER_WITH_KEY_BUILT_IN = 0xc2,
	K_WRITER_NO_KEY = 0x03,
	K_WRITER_NO_KEY_BUILT_IN = 0xc3,
	K_READER_NO_KEY = 0x04,
	K_READER_NO_KEY_BUILT_IN = 0xc4,
	K_READER_WITH_KEY = 0x07,
	K_READER_WITH_KEY_BUILT_IN = 0xc7,
	K_WRITER_GROUP = 0x08,
	K_WRITER_GROUP_BUILT_IN = 0xc8,
	K_READER_GROUP = 0x09,
	K_READER_GROUP_BUILT_IN = 0xc9,
}EntityIdKind_t;

#endif /*__GSTONE_ENUMTYPE_API_H*/
