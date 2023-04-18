cmake_minimum_required(VERSION 3.10)

project(hmw-cyclonedds-test)

add_subdirectory(cycloneDDS_IDL)

add_executable(hmw_cyclonedds_test_convert_statusmask
    ${PROJECT_SOURCE_DIR}/../src/converter/StatusMaskConverter.cpp
    test_convert_statusmask.cc)

add_executable(hmw_cyclonedds_test_convert_status
    ${PROJECT_SOURCE_DIR}/../src/converter/StatusConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/InstanceHandleConverter.cpp
    test_convert_status.cc)

add_executable(hmw_cyclonedds_test_convert_qos
    ${PROJECT_SOURCE_DIR}/../src/converter/QosConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/LocatorKindConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/hmw/config_loader.cpp
    ${PROJECT_SOURCE_DIR}/../src/utils/StringUtils.cpp
    test_convert_qos.cc)

add_executable(hmw_cyclonedds_test_convert_ret_type
    ${PROJECT_SOURCE_DIR}/../src/converter/RetTypeConverter.cpp
    test_convert_ret_type.cc)

add_executable(hmw_cyclonedds_test_convert_instance_handle
    ${PROJECT_SOURCE_DIR}/../src/converter/InstanceHandleConverter.cpp
    test_convert_instance_handle.cc)

add_executable(hmw_cyclonedds_test_domain_participant
    ${PROJECT_SOURCE_DIR}/../src/hmw_entity/domain_participant.cpp
    ${PROJECT_SOURCE_DIR}/../src/hmw_entity/topic.cpp
    ${PROJECT_SOURCE_DIR}/../src/hmw/config_loader.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/StatusMaskConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/StatusConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/QosConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/RetTypeConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/GuidConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/InstanceHandleConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/LocatorKindConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/entity_impl/HmwDomainParticipantImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/entity_impl/HmwTopicImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/entity_impl/HmwSubscriberImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/entity_impl/HmwDataWriterImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/entity_impl/HmwDataReaderImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/listener_impl/DomainParticipantListenerImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/listener_impl/TopicListenerImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/rtps/Guid.cpp
    ${PROJECT_SOURCE_DIR}/../src/rtps/GuidUtils.cpp
    ${PROJECT_SOURCE_DIR}/../src/utils/StringUtils.cpp
    ${PROJECT_SOURCE_DIR}/../src/utils/ParticipantMonitor.cpp
    # ${PROJECT_SOURCE_DIR}/test_config_loader_resource/HelloWorldPubSubTypes.cxx
    # ${PROJECT_SOURCE_DIR}/test_config_loader_resource/HelloWorld.cxx
    test_domain_participant.cc)

add_executable(hmw_cyclonedds_test_publisher
    ${PROJECT_SOURCE_DIR}/../src/hmw_entity/domain_participant.cpp
    ${PROJECT_SOURCE_DIR}/../src/hmw_entity/publisher.cpp
    ${PROJECT_SOURCE_DIR}/../src/hmw_entity/topic.cpp
    ${PROJECT_SOURCE_DIR}/../src/hmw/config_loader.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/StatusMaskConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/StatusConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/QosConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/LocatorKindConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/RetTypeConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/DataConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/InstanceHandleConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/GuidConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/WriteParamsConverter.cpp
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
    # ${PROJECT_SOURCE_DIR}/test_config_loader_resource/HelloWorldPubSubTypes.cxx
    # ${PROJECT_SOURCE_DIR}/test_config_loader_resource/HelloWorld.cxx
    ${PROJECT_SOURCE_DIR}/../src/utils/StringUtils.cpp
    ${PROJECT_SOURCE_DIR}/../src/utils/ParticipantMonitor.cpp
    test_publisher.cc)

add_executable(hmw_cyclonedds_test_subscriber
    ${PROJECT_SOURCE_DIR}/../src/hmw_entity/domain_participant.cpp
    ${PROJECT_SOURCE_DIR}/../src/hmw_entity/subscriber.cpp
    ${PROJECT_SOURCE_DIR}/../src/hmw_entity/topic.cpp
    ${PROJECT_SOURCE_DIR}/../src/hmw/config_loader.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/StatusMaskConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/StatusConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/QosConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/RetTypeConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/DataConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/SampleInfoConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/GuidConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/InstanceHandleConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/LocatorKindConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/entity_impl/HmwDomainParticipantImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/entity_impl/HmwSubscriberImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/entity_impl/HmwDataWriterImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/entity_impl/HmwDataReaderImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/entity_impl/HmwTopicImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/listener_impl/DomainParticipantListenerImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/listener_impl/SubscriberListenerImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/listener_impl/DataReaderListenerImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/listener_impl/TopicListenerImpl.cpp
    # ${PROJECT_SOURCE_DIR}/test_config_loader_resource/HelloWorldPubSubTypes.cxx
    # ${PROJECT_SOURCE_DIR}/test_config_loader_resource/HelloWorld.cxx
    ${PROJECT_SOURCE_DIR}/../src/utils/StringUtils.cpp
    ${PROJECT_SOURCE_DIR}/../src/utils/ParticipantMonitor.cpp
    test_subscriber.cc)

add_executable(hmw_cyclonedds_test_convert_sample_info
    ${PROJECT_SOURCE_DIR}/../src/converter/SampleInfoConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/InstanceHandleConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/GuidConverter.cpp
    test_convert_sample_info.cc)

add_executable(hmw_cyclonedds_test_convert_guid
    ${PROJECT_SOURCE_DIR}/../src/converter/GuidConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/hmw_entity/domain_participant.cpp
    ${PROJECT_SOURCE_DIR}/../src/hmw_entity/topic.cpp
    ${PROJECT_SOURCE_DIR}/../src/hmw/config_loader.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/StatusMaskConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/StatusConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/QosConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/RetTypeConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/GuidConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/InstanceHandleConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/LocatorKindConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/entity_impl/HmwDomainParticipantImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/entity_impl/HmwTopicImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/entity_impl/HmwSubscriberImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/entity_impl/HmwDataWriterImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/entity_impl/HmwDataReaderImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/listener_impl/DomainParticipantListenerImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/listener_impl/TopicListenerImpl.cpp
    ${PROJECT_SOURCE_DIR}/../src/utils/StringUtils.cpp
    ${PROJECT_SOURCE_DIR}/../src/utils/ParticipantMonitor.cpp
    test_convert_guid.cc)

add_executable(hmw_cyclonedds_test_log
    test_log.cc)

add_executable(hmw_cyclonedds_test_identifier
    ${PROJECT_SOURCE_DIR}/../src/hmw/identifier.cpp
    test_identifier.cc)

# add_executable(hmw_cyclonedds_test_config_loader
#     ${PROJECT_SOURCE_DIR}/../src/hmw/config_loader.cpp
#     ${PROJECT_SOURCE_DIR}/../src/converter/QosConverter.cpp
#     ${PROJECT_SOURCE_DIR}/../src/converter/LocatorKindConverter.cpp
#     ${PROJECT_SOURCE_DIR}/test_config_loader_resource/HelloWorld.h
#     ${PROJECT_SOURCE_DIR}/test_config_loader_resource/HelloWorld.cxx
#     ${PROJECT_SOURCE_DIR}/test_config_loader_resource/HelloWorldPubSubTypes.cxx
#     ${PROJECT_SOURCE_DIR}/test_config_loader_resource/HelloWorldPubSubTypes.h
#     ${PROJECT_SOURCE_DIR}/../src/utils/StringUtils.cpp
#     test_config_loader.cc)

# add_executable(hmw_cyclonedds_test_convert_write_params
#     ${PROJECT_SOURCE_DIR}/../src/converter/GuidConverter.cpp
#     ${PROJECT_SOURCE_DIR}/../src/converter/WriteParamsConverter.cpp
#     test_convert_write_params.cc)

set(libcyclonedds ~/zh/cyclonedds-0.10.3/cyclonedds-0.10.3/build/lib/libddsc.so.0.10.3)

target_link_libraries(hmw_cyclonedds_test_convert_statusmask gtest gtest_main pthread hmw ${libcyclonedds})
target_link_libraries(hmw_cyclonedds_test_convert_status gtest gtest_main pthread hmw ${libcyclonedds})
target_link_libraries(hmw_cyclonedds_test_convert_qos gtest gtest_main pthread hmw ${libcyclonedds})
target_link_libraries(hmw_cyclonedds_test_convert_ret_type gtest gtest_main pthread hmw ${libcyclonedds})
target_link_libraries(hmw_cyclonedds_test_convert_instance_handle gtest gtest_main pthread hmw ${libcyclonedds})
target_link_libraries(hmw_cyclonedds_test_convert_sample_info gtest gtest_main pthread hmw ${libcyclonedds})
target_link_libraries(hmw_cyclonedds_test_convert_guid gtest gtest_main pthread hmw ${libcyclonedds})
target_link_libraries(hmw_cyclonedds_test_domain_participant gtest gtest_main pthread hmw ${libcyclonedds} HelloWorldData_Msg)
target_link_libraries(hmw_cyclonedds_test_publisher gtest gtest_main pthread hmw ${libcyclonedds} HelloWorldData_Msg)
target_link_libraries(hmw_cyclonedds_test_subscriber gtest gtest_main pthread hmw ${libcyclonedds} HelloWorldData_Msg)
target_link_libraries(hmw_cyclonedds_test_log gtest gtest_main pthread)
target_link_libraries(hmw_cyclonedds_test_identifier gtest gtest_main pthread hmw)
# target_link_libraries(hmw_cyclonedds_test_convert_write_params gtest gtest_main pthread hmw ${libcyclonedds})
# target_link_libraries(hmw_cyclonedds_test_config_loader gtest gtest_main pthread hmw ${libcyclonedds})

# install(TARGETS
#         hmw_cyclonedds_test_convert_statusmask hmw_cyclonedds_test_convert_status
#         hmw_cyclonedds_test_convert_qos hmw_cyclonedds_test_convert_ret_type
#         hmw_cyclonedds_test_convert_instance_handle hmw_cyclonedds_test_convert_sample_info
#         hmw_cyclonedds_test_convert_guid hmw_cyclonedds_test_convert_write_params
#         hmw_cyclonedds_test_domain_participant hmw_cyclonedds_test_publisher
#         hmw_cyclonedds_test_subscriber hmw_cyclonedds_test_log
#         RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}/hmw_cyclonedds/test)
install(DIRECTORY ./test_config_loader_resource/
        DESTINATION ${CMAKE_INSTALL_BINDIR}/hmw_cyclonedds/test
        FILES_MATCHING PATTERN "*.xml")