/**
*Author: zz
*Date: 2020/12/13
*Desc: 
*/
#ifndef __GSTONE_FORWARDDECLARATION_API_H
#define __GSTONE_FORWARDDECLARATION_API_H

namespace dds
{
namespace domain
{
    class DomainParticipant;
    class DomainParticipantListener;
    class RemoteParticipantInfo;
    typedef DomainParticipant* DomainParticipant_ptr;
}
namespace core
{
    class StatusCondition;
    typedef StatusCondition* StatusCondition_ptr;
}

namespace pub
{
    class DataWriter;
    class Publisher;
    class DataWriterListener;
    class PublisherListener;
    typedef DataWriter* DataWriter_ptr;
    typedef Publisher* Publisher_ptr;
}

namespace sub
{
    class DataReaderListener;
    class SubscriberListener;
    class Subscriber;
    class DataReader;
	class DataReaderRTPSListener;

    typedef Subscriber* Subscriber_ptr;
    typedef DataReader* DataReader_ptr;
}

namespace topic
{
    class Topic;
	class TopicDescription;
    typedef Topic* Topic_ptr;
	typedef TopicDescription * TopicDescription_ptr;
}
}

class TopicDataType;
#endif /*__GSTONE_FORWARDDECLARATION_API_H*/
