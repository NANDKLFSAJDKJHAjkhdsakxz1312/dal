cmake_minimum_required(VERSION 3.5)

project(hmw-fastdds-test)

add_executable(hmw_test_convert_statusmask
    ${PROJECT_SOURCE_DIR}/../src/StatusMaskConverter.cpp
    test_convert_statusmask.cc)

add_executable(hmw_test_convert_status
    ${PROJECT_SOURCE_DIR}/../src/StatusConverter.cpp
    test_convert_status.cc)

add_executable(hmw_test_convert_qos
    ${PROJECT_SOURCE_DIR}/../src/QosConverter.cpp
    test_convert_qos.cc)

add_executable(hmw_test_convert_ret_type
    ${PROJECT_SOURCE_DIR}/../src/RetTypeConverter.cpp
    test_convert_ret_type.cc)

add_executable(hmw_test_convert_instance_handle
    ${PROJECT_SOURCE_DIR}/../src/instance_handle_convert.cpp
    test_convert_instance_handle.cc)

add_executable(hmw_test_domain_participant
    ${PROJECT_SOURCE_DIR}/../src/domain_participant.cpp
    ${PROJECT_SOURCE_DIR}/../src/topic.cpp
    ${PROJECT_SOURCE_DIR}/../src/StatusMaskConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/StatusConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/QosConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/RetTypeConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/HmwDomainParticipantImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/HmwTopicImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/HmwSubscriberImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/HmwDataWriterImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/HmwDataReaderImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/DomainParticipantListenerImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/TopicListenerImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/HelloWorldPubSubTypes.cxx
    ${PROJECT_SOURCE_DIR}/../src/HelloWorld.cxx
    test_domain_participant.cc)

add_executable(hmw_test_publisher
    ${PROJECT_SOURCE_DIR}/../src/domain_participant.cpp
    ${PROJECT_SOURCE_DIR}/../src/publisher.cpp
    ${PROJECT_SOURCE_DIR}/../src/topic.cpp
    ${PROJECT_SOURCE_DIR}/../src/StatusMaskConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/StatusConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/QosConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/RetTypeConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/DataConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/instance_handle_convert.cpp
    ${PROJECT_SOURCE_DIR}/../src/HmwDomainParticipantImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/HmwPublisherImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/HmwSubscriberImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/HmwDataWriterImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/HmwDataReaderImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/HmwTopicImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/DomainParticipantListenerImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/PublisherListenerImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/DataWriterListenerImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/TopicListenerImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/HelloWorldPubSubTypes.cxx
    ${PROJECT_SOURCE_DIR}/../src/HelloWorld.cxx
    test_publisher.cc)

add_executable(hmw_test_subscriber
    ${PROJECT_SOURCE_DIR}/../src/domain_participant.cpp
    ${PROJECT_SOURCE_DIR}/../src/subscriber.cpp
    ${PROJECT_SOURCE_DIR}/../src/topic.cpp
    ${PROJECT_SOURCE_DIR}/../src/StatusMaskConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/StatusConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/QosConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/RetTypeConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/DataConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/SampleInfoConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/HmwDomainParticipantImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/HmwSubscriberImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/HmwDataWriterImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/HmwDataReaderImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/HmwTopicImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/DomainParticipantListenerImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/SubscriberListenerImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/DataReaderListenerImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/TopicListenerImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/HelloWorldPubSubTypes.cxx
    ${PROJECT_SOURCE_DIR}/../src/HelloWorld.cxx
    test_subscriber.cc)

add_executable(hmw_test_convert_sample_info
    ${PROJECT_SOURCE_DIR}/../src/SampleInfoConverter.cpp
    test_convert_sample_info.cc)

target_link_libraries(hmw_test_convert_statusmask gtest gtest_main pthread hmw fastrtps)
target_link_libraries(hmw_test_convert_status gtest gtest_main pthread hmw fastrtps)
target_link_libraries(hmw_test_convert_qos gtest gtest_main pthread hmw fastrtps)
target_link_libraries(hmw_test_convert_ret_type gtest gtest_main pthread hmw fastrtps)
target_link_libraries(hmw_test_convert_instance_handle gtest gtest_main pthread hmw fastrtps)
target_link_libraries(hmw_test_convert_sample_info gtest gtest_main pthread fastrtps)
target_link_libraries(hmw_test_domain_participant gtest gtest_main pthread hmw fastrtps fastcdr)
target_link_libraries(hmw_test_publisher gtest gtest_main pthread hmw fastrtps fastcdr)
target_link_libraries(hmw_test_subscriber gtest gtest_main pthread hmw fastrtps fastcdr)