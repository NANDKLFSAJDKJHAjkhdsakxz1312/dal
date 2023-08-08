cmake_minimum_required(VERSION 3.5)

project(dal-greenstonedds-test)

add_executable(dal_greenstonedds_test_convert_statusmask
    ${PROJECT_SOURCE_DIR}/../src/converter/StatusMaskConverter.cpp
    test_convert_statusmask.cc)

add_executable(dal_greenstonedds_test_convert_status
    ${PROJECT_SOURCE_DIR}/../src/converter/StatusConverter.cpp
    test_convert_status.cc)

add_executable(dal_greenstonedds_test_convert_qos
    ${PROJECT_SOURCE_DIR}/../src/converter/LocatorKindConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/utils/StringUtils.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/QosConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/utils/ConfigParse.cpp
    test_convert_qos.cc)

add_executable(dal_greenstonedds_test_convert_ret_type
    ${PROJECT_SOURCE_DIR}/../src/converter/RetTypeConverter.cpp
    test_convert_ret_type.cc)

add_executable(dal_greenstonedds_test_convert_instance_handle
    ${PROJECT_SOURCE_DIR}/../src/converter/InstanceHandleConverter.cpp
    test_convert_instance_handle.cc)

add_executable(dal_greenstonedds_test_convert_sample_info
    ${PROJECT_SOURCE_DIR}/../src/converter/SampleInfoConverter.cpp
    test_convert_sample_info.cc)

add_executable(dal_greenstonedds_test_convert_guid
    ${PROJECT_SOURCE_DIR}/../src/converter/GuidConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/dal_entity/domain_participant.cpp
    ${PROJECT_SOURCE_DIR}/../src/dal_entity/topic.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/StatusMaskConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/StatusConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/QosConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/RetTypeConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/GuidConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/entity_impl/DalDomainParticipantImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/entity_impl/DalTopicImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/entity_impl/DalSubscriberImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/entity_impl/DalDataWriterImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/entity_impl/DalDataReaderImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/listener_impl/DomainParticipantListenerImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/listener_impl/TopicListenerImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/LocatorKindConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/utils/StringUtils.cpp
    ${PROJECT_SOURCE_DIR}/../src/utils/ConfigParse.cpp
    ${PROJECT_SOURCE_DIR}/../src/dal/config_loader.cpp
    test_convert_guid.cc)

AUX_SOURCE_DIRECTORY(${PROJECT_SOURCE_DIR}/../utils UTILS_SRCS)

add_executable(dal_greenstonedds_test_domain_participant
    ${PROJECT_SOURCE_DIR}/../src/dal_entity/domain_participant.cpp
    ${PROJECT_SOURCE_DIR}/../src/dal_entity/topic.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/StatusMaskConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/StatusConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/QosConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/RetTypeConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/GuidConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/entity_impl/DalDomainParticipantImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/entity_impl/DalTopicImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/entity_impl/DalSubscriberImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/entity_impl/DalDataWriterImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/entity_impl/DalDataReaderImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/listener_impl/DomainParticipantListenerImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/listener_impl/TopicListenerImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/rtps/Guid.cpp
    ${PROJECT_SOURCE_DIR}/../src/rtps/GuidUtils.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/LocatorKindConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/utils/StringUtils.cpp
    ${PROJECT_SOURCE_DIR}/../src/utils/ConfigParse.cpp
    ${PROJECT_SOURCE_DIR}/data_type/HelloWorldTopicDataType.cpp
    ${PROJECT_SOURCE_DIR}/data_type/HelloWorld.cpp
    ${PROJECT_SOURCE_DIR}/../src/dal/config_loader.cpp
    ${UTILS_SRCS}
    test_domain_participant.cc)

add_executable(dal_greenstonedds_test_publisher
    ${PROJECT_SOURCE_DIR}/../src/dal_entity/domain_participant.cpp
    ${PROJECT_SOURCE_DIR}/../src/dal_entity/publisher.cpp
    ${PROJECT_SOURCE_DIR}/../src/dal_entity/topic.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/StatusMaskConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/StatusConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/QosConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/RetTypeConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/DataConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/InstanceHandleConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/GuidConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/entity_impl/DalDomainParticipantImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/entity_impl/DalPublisherImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/entity_impl/DalSubscriberImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/entity_impl/DalDataWriterImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/entity_impl/DalDataReaderImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/entity_impl/DalTopicImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/listener_impl/DomainParticipantListenerImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/listener_impl/PublisherListenerImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/listener_impl/DataWriterListenerImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/listener_impl/TopicListenerImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/LocatorKindConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/utils/StringUtils.cpp
    ${PROJECT_SOURCE_DIR}/../src/utils/ConfigParse.cpp
    ${PROJECT_SOURCE_DIR}/data_type/HelloWorldTopicDataType.cpp
    ${PROJECT_SOURCE_DIR}/data_type/HelloWorld.cpp
    ${PROJECT_SOURCE_DIR}/../src/dal/config_loader.cpp
    test_publisher.cc)

add_executable(dal_greenstonedds_test_subscriber
    ${PROJECT_SOURCE_DIR}/../src/dal_entity/domain_participant.cpp
    ${PROJECT_SOURCE_DIR}/../src/dal_entity/subscriber.cpp
    ${PROJECT_SOURCE_DIR}/../src/dal_entity/topic.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/StatusMaskConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/StatusConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/QosConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/RetTypeConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/DataConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/SampleInfoConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/GuidConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/entity_impl/DalDomainParticipantImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/entity_impl/DalSubscriberImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/entity_impl/DalDataWriterImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/entity_impl/DalDataReaderImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/entity_impl/DalTopicImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/listener_impl/DomainParticipantListenerImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/listener_impl/SubscriberListenerImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/listener_impl/DataReaderListenerImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/listener_impl/TopicListenerImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/LocatorKindConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/utils/StringUtils.cpp
    ${PROJECT_SOURCE_DIR}/../src/utils/ConfigParse.cpp
    ${PROJECT_SOURCE_DIR}/data_type/HelloWorldTopicDataType.cpp
    ${PROJECT_SOURCE_DIR}/data_type/HelloWorld.cpp
    ${PROJECT_SOURCE_DIR}/../src/dal/config_loader.cpp
    test_subscriber.cc)

add_executable(dal_greenstonedds_test_config_loader
    ${PROJECT_SOURCE_DIR}/../src/dal/config_loader.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/QosConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/LocatorKindConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/utils/StringUtils.cpp
    ${PROJECT_SOURCE_DIR}/../src/utils/ConfigParse.cpp
    ${PROJECT_SOURCE_DIR}/data_type/HelloWorldTopicDataType.cpp
    ${PROJECT_SOURCE_DIR}/data_type/HelloWorld.cpp
    test_config_loader.cc)


add_executable(dal_greenstonedds_test_log
    test_log.cc)

target_link_libraries(dal_greenstonedds_test_convert_statusmask gtest gtest_main pthread dal greenstone-DCPS)
target_link_libraries(dal_greenstonedds_test_convert_status gtest gtest_main pthread dal greenstone-DCPS)
target_link_libraries(dal_greenstonedds_test_convert_qos gtest gtest_main pthread dal greenstone-DCPS)
target_link_libraries(dal_greenstonedds_test_convert_ret_type gtest gtest_main pthread dal greenstone-DCPS)
target_link_libraries(dal_greenstonedds_test_convert_instance_handle gtest gtest_main pthread dal greenstone-DCPS)
target_link_libraries(dal_greenstonedds_test_convert_sample_info gtest gtest_main pthread greenstone-DCPS)
target_link_libraries(dal_greenstonedds_test_convert_guid gtest gtest_main pthread dal greenstone-DCPS)
target_link_libraries(dal_greenstonedds_test_domain_participant gtest gtest_main pthread dal greenstone-DCPS)
target_link_libraries(dal_greenstonedds_test_publisher gtest gtest_main pthread dal greenstone-DCPS)
target_link_libraries(dal_greenstonedds_test_subscriber gtest gtest_main pthread dal greenstone-DCPS)
target_link_libraries(dal_greenstonedds_test_config_loader gtest gtest_main pthread dal greenstone-DCPS)
target_link_libraries(dal_greenstonedds_test_log gtest gtest_main pthread)

install(TARGETS
        dal_greenstonedds_test_convert_statusmask dal_greenstonedds_test_convert_status
        dal_greenstonedds_test_convert_qos dal_greenstonedds_test_convert_ret_type
        dal_greenstonedds_test_convert_instance_handle dal_greenstonedds_test_convert_sample_info
        dal_greenstonedds_test_convert_guid dal_greenstonedds_test_domain_participant
        dal_greenstonedds_test_publisher dal_greenstonedds_test_subscriber
        dal_greenstonedds_test_config_loader dal_greenstonedds_test_log
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}/dal/dal_greenstonedds/test)
install(FILES "config.json"
        DESTINATION ${CMAKE_INSTALL_BINDIR}/dal/dal_greenstonedds/test)