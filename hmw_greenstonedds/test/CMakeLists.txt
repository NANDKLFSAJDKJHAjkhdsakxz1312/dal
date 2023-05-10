cmake_minimum_required(VERSION 3.5)

project(hmw-greenstonedds-test)

add_executable(hmw_greenstonedds_test_convert_statusmask
    ${PROJECT_SOURCE_DIR}/../src/converter/StatusMaskConverter.cpp
    test_convert_statusmask.cc)

add_executable(hmw_greenstonedds_test_convert_status
    ${PROJECT_SOURCE_DIR}/../src/converter/StatusConverter.cpp
    test_convert_status.cc)

add_executable(hmw_greenstonedds_test_convert_qos
    ${PROJECT_SOURCE_DIR}/../src/converter/LocatorKindConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/utils/StringUtils.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/QosConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/utils/ConfigParse.cpp
    test_convert_qos.cc)

add_executable(hmw_greenstonedds_test_convert_ret_type
    ${PROJECT_SOURCE_DIR}/../src/converter/RetTypeConverter.cpp
    test_convert_ret_type.cc)

add_executable(hmw_greenstonedds_test_convert_instance_handle
    ${PROJECT_SOURCE_DIR}/../src/converter/InstanceHandleConverter.cpp
    test_convert_instance_handle.cc)

add_executable(hmw_greenstonedds_test_convert_sample_info
    ${PROJECT_SOURCE_DIR}/../src/converter/SampleInfoConverter.cpp
    test_convert_sample_info.cc)

add_executable(hmw_greenstonedds_test_convert_guid
    ${PROJECT_SOURCE_DIR}/../src/converter/GuidConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/hmw_entity/domain_participant.cpp
    ${PROJECT_SOURCE_DIR}/../src/hmw_entity/topic.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/StatusMaskConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/StatusConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/QosConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/RetTypeConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/GuidConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/entity_impl/HmwDomainParticipantImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/entity_impl/HmwTopicImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/entity_impl/HmwSubscriberImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/entity_impl/HmwDataWriterImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/entity_impl/HmwDataReaderImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/listener_impl/DomainParticipantListenerImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/listener_impl/TopicListenerImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/LocatorKindConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/utils/StringUtils.cpp
    ${PROJECT_SOURCE_DIR}/../src/utils/ConfigParse.cpp
    ${PROJECT_SOURCE_DIR}/../src/hmw/config_loader.cpp
    test_convert_guid.cc)

AUX_SOURCE_DIRECTORY(${PROJECT_SOURCE_DIR}/../utils UTILS_SRCS)

add_executable(hmw_greenstonedds_test_domain_participant
    ${PROJECT_SOURCE_DIR}/../src/hmw_entity/domain_participant.cpp
    ${PROJECT_SOURCE_DIR}/../src/hmw_entity/topic.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/StatusMaskConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/StatusConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/QosConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/RetTypeConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/GuidConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/entity_impl/HmwDomainParticipantImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/entity_impl/HmwTopicImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/entity_impl/HmwSubscriberImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/entity_impl/HmwDataWriterImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/entity_impl/HmwDataReaderImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/listener_impl/DomainParticipantListenerImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/listener_impl/TopicListenerImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/rtps/Guid.cpp
    ${PROJECT_SOURCE_DIR}/../src/rtps/GuidUtils.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/LocatorKindConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/utils/StringUtils.cpp
    ${PROJECT_SOURCE_DIR}/../src/utils/ConfigParse.cpp
    ${PROJECT_SOURCE_DIR}/data_type/HelloWorldTopicDataType.cpp
    ${PROJECT_SOURCE_DIR}/data_type/HelloWorld.cpp
    ${PROJECT_SOURCE_DIR}/../src/hmw/config_loader.cpp
    ${UTILS_SRCS}
    test_domain_participant.cc)

add_executable(hmw_greenstonedds_test_publisher
    ${PROJECT_SOURCE_DIR}/../src/hmw_entity/domain_participant.cpp
    ${PROJECT_SOURCE_DIR}/../src/hmw_entity/publisher.cpp
    ${PROJECT_SOURCE_DIR}/../src/hmw_entity/topic.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/StatusMaskConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/StatusConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/QosConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/RetTypeConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/DataConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/InstanceHandleConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/GuidConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/entity_impl/HmwDomainParticipantImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/entity_impl/HmwPublisherImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/entity_impl/HmwSubscriberImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/entity_impl/HmwDataWriterImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/entity_impl/HmwDataReaderImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/entity_impl/HmwTopicImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/listener_impl/DomainParticipantListenerImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/listener_impl/PublisherListenerImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/listener_impl/DataWriterListenerImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/listener_impl/TopicListenerImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/LocatorKindConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/utils/StringUtils.cpp
    ${PROJECT_SOURCE_DIR}/../src/utils/ConfigParse.cpp
    ${PROJECT_SOURCE_DIR}/data_type/HelloWorldTopicDataType.cpp
    ${PROJECT_SOURCE_DIR}/data_type/HelloWorld.cpp
    ${PROJECT_SOURCE_DIR}/../src/hmw/config_loader.cpp
    test_publisher.cc)

add_executable(hmw_greenstonedds_test_subscriber
    ${PROJECT_SOURCE_DIR}/../src/hmw_entity/domain_participant.cpp
    ${PROJECT_SOURCE_DIR}/../src/hmw_entity/subscriber.cpp
    ${PROJECT_SOURCE_DIR}/../src/hmw_entity/topic.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/StatusMaskConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/StatusConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/QosConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/RetTypeConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/DataConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/SampleInfoConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/GuidConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/entity_impl/HmwDomainParticipantImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/entity_impl/HmwSubscriberImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/entity_impl/HmwDataWriterImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/entity_impl/HmwDataReaderImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/entity_impl/HmwTopicImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/listener_impl/DomainParticipantListenerImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/listener_impl/SubscriberListenerImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/listener_impl/DataReaderListenerImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/listener_impl/TopicListenerImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/LocatorKindConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/utils/StringUtils.cpp
    ${PROJECT_SOURCE_DIR}/../src/utils/ConfigParse.cpp
    ${PROJECT_SOURCE_DIR}/data_type/HelloWorldTopicDataType.cpp
    ${PROJECT_SOURCE_DIR}/data_type/HelloWorld.cpp
    ${PROJECT_SOURCE_DIR}/../src/hmw/config_loader.cpp
    test_subscriber.cc)

add_executable(hmw_greenstonedds_test_config_loader
    ${PROJECT_SOURCE_DIR}/../src/hmw/config_loader.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/QosConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/LocatorKindConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/utils/StringUtils.cpp
    ${PROJECT_SOURCE_DIR}/../src/utils/ConfigParse.cpp
    ${PROJECT_SOURCE_DIR}/data_type/HelloWorldTopicDataType.cpp
    ${PROJECT_SOURCE_DIR}/data_type/HelloWorld.cpp
    test_config_loader.cc)


add_executable(hmw_greenstonedds_test_log
    test_log.cc)

target_link_libraries(hmw_greenstonedds_test_convert_statusmask gtest gtest_main pthread hmw greenstone-DCPS)
target_link_libraries(hmw_greenstonedds_test_convert_status gtest gtest_main pthread hmw greenstone-DCPS)
target_link_libraries(hmw_greenstonedds_test_convert_qos gtest gtest_main pthread hmw greenstone-DCPS)
target_link_libraries(hmw_greenstonedds_test_convert_ret_type gtest gtest_main pthread hmw greenstone-DCPS)
target_link_libraries(hmw_greenstonedds_test_convert_instance_handle gtest gtest_main pthread hmw greenstone-DCPS)
target_link_libraries(hmw_greenstonedds_test_convert_sample_info gtest gtest_main pthread greenstone-DCPS)
target_link_libraries(hmw_greenstonedds_test_convert_guid gtest gtest_main pthread hmw greenstone-DCPS)
target_link_libraries(hmw_greenstonedds_test_domain_participant gtest gtest_main pthread hmw greenstone-DCPS)
target_link_libraries(hmw_greenstonedds_test_publisher gtest gtest_main pthread hmw greenstone-DCPS)
target_link_libraries(hmw_greenstonedds_test_subscriber gtest gtest_main pthread hmw greenstone-DCPS)
target_link_libraries(hmw_greenstonedds_test_config_loader gtest gtest_main pthread hmw greenstone-DCPS)
target_link_libraries(hmw_greenstonedds_test_log gtest gtest_main pthread)

install(TARGETS
        hmw_greenstonedds_test_convert_statusmask hmw_greenstonedds_test_convert_status
        hmw_greenstonedds_test_convert_qos hmw_greenstonedds_test_convert_ret_type
        hmw_greenstonedds_test_convert_instance_handle hmw_greenstonedds_test_convert_sample_info
        hmw_greenstonedds_test_convert_guid hmw_greenstonedds_test_domain_participant
        hmw_greenstonedds_test_publisher hmw_greenstonedds_test_subscriber
        hmw_greenstonedds_test_config_loader hmw_greenstonedds_test_log
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}/hmw/hmw_greenstonedds/test)
install(FILES "config.json"
        DESTINATION ${CMAKE_INSTALL_BINDIR}/hmw/hmw_greenstonedds/test)