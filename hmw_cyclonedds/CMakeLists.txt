cmake_minimum_required(VERSION 3.10)

project(hmw_cyclonedds)

include_directories(/opt/bstos/2.3.0.4/sysroots/aarch64-bst-linux/usr/include/cyclonedds)
include_directories(${PROJECT_SOURCE_DIR}/include) 

# include_directories(~/zh/cyclonedds-0.10.3/output/include/dds)
# include_directories(~/zh/cyclonedds-0.10.3/output/include/ddsc)

# include_directories(~/zh/cyclonedds-0.10.3/cyclonedds-0.10.3/src/core/ddsc/include)
# include_directories(~/zh/cyclonedds-0.10.3/cyclonedds-0.10.3/src/core/ddsi/include)
# include_directories(~/zh/cyclonedds-0.10.3/cyclonedds-0.10.3/src/core/ddsrt/include)
# include_directories(~/zh/cyclonedds-0.10.3/cyclonedds-0.10.3/src/ddsrt/include)
# include_directories(~/zh/cyclonedds-0.10.3/cyclonedds-0.10.3/build/src/core/include)
# include_directories(~/zh/cyclonedds-0.10.3/cyclonedds-0.10.3/build/src/ddsrt/include)

add_library(hmw_cyclonedds SHARED
    src/hmw/hmw.cpp
    src/hmw/identifier.cpp
    src/hmw/config_loader.cpp
    src/hmw_entity/domain_participant.cpp
    src/hmw_entity/topic.cpp
    src/hmw_entity/publisher.cpp
    src/hmw_entity/subscriber.cpp
    src/converter/StatusConverter.cpp
    src/converter/StatusMaskConverter.cpp
    src/converter/QosConverter.cpp
    src/converter/DataConverter.cpp
    src/converter/SampleInfoConverter.cpp
    src/converter/RetTypeConverter.cpp
    src/converter/InstanceHandleConverter.cpp
    src/converter/GuidConverter.cpp
    src/converter/LocatorKindConverter.cpp
    src/listener_impl/DomainParticipantListenerImpl.cpp
    src/listener_impl/PublisherListenerImpl.cpp
    src/listener_impl/SubscriberListenerImpl.cpp
    src/listener_impl/TopicListenerImpl.cpp
    src/listener_impl/DataWriterListenerImpl.cpp
    src/listener_impl/DataReaderListenerImpl.cpp
    src/entity_impl/HmwDomainParticipantImpl.cpp
    src/entity_impl/HmwPublisherImpl.cpp
    src/entity_impl/HmwSubscriberImpl.cpp
    src/entity_impl/HmwTopicImpl.cpp
    src/entity_impl/HmwDataWriterImpl.cpp
    src/entity_impl/HmwDataReaderImpl.cpp
    src/utils/StringUtils.cpp
    src/utils/ParticipantMonitor.cpp
    src/rtps/Guid.cpp)

set(libcyclonedds ~/zh/cyclonedds-0.10.3/output_arm/lib/libddsc.so.0.10.3)

target_link_libraries(hmw_cyclonedds ${libcyclonedds})

add_subdirectory(test)
add_subdirectory(TestCases)

install(TARGETS hmw_cyclonedds
        LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR})
install(DIRECTORY ${PROJECT_SOURCE_DIR}/include/
        DESTINATION include)
