cmake_minimum_required(VERSION 3.5)

project(hmw_fastdds)

include_directories(${PROJECT_SOURCE_DIR}/include)

add_library(hmw_fastdds SHARED
    src/HelloWorld.cxx
    src/HelloWorldPubSubTypes.cxx
    src/hmw.cpp
    src/domain_participant.cpp
    src/topic.cpp
    src/publisher.cpp
    src/subscriber.cpp
    src/StatusConverter.cpp
    src/StatusMaskConverter.cpp
    src/QosConverter.cpp
    src/DataConverter.cpp
    src/SampleInfoConverter.cpp
    src/RetTypeConverter.cpp
    src/InstanceHandleConverter.cpp
    src/DomainParticipantListenerImpl.cpp
    src/PublisherListenerImpl.cpp
    src/SubscriberListenerImpl.cpp
    src/TopicListenerImpl.cpp
    src/DataWriterListenerImpl.cpp
    src/DataReaderListenerImpl.cpp
    src/HmwDomainParticipantImpl.cpp
    src/HmwPublisherImpl.cpp
    src/HmwSubscriberImpl.cpp
    src/HmwTopicImpl.cpp
    src/HmwDataWriterImpl.cpp
    src/HmwDataReaderImpl.cpp)

target_link_libraries(hmw_fastdds fastrtps)

add_subdirectory(test)
