cmake_minimum_required(VERSION 3.10)

project(hmw_cyclonedds)

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O0 -std=c++17")

include_directories($ENV{SDKTARGETSYSROOT}/usr/include/cyclonedds)
include_directories($ENV{SDKTARGETSYSROOT}/usr/include/cyclonedds/dds)
include_directories(${PROJECT_SOURCE_DIR}/include)
include_directories(${RECIPE_SYSROOT}/usr/include/cyclonedds)

message("warning" ${RECIPE_SYSROOT})
message("warning" $ENV{SDKTARGETSYSROOT})
message("warning" ${PROJECT_SOURCE_DIR})

add_library(hmw_cyclonedds SHARED
    src/hmw/identifier.cpp
    src/hmw/config_loader.cpp
    src/hmw/utils.c
    src/hmw/allocator.c
    src/hmw/version.cpp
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
    src/rtps/Guid.cpp
    src/utils/StringUtils.cpp
    src/utils/TopicDescriptorManager.cpp
    src/utils/DomainConfigMap.cpp
    src/utils/ParticipantMonitor.cpp)

target_link_libraries(hmw_cyclonedds ddsc)

add_subdirectory(test)
add_subdirectory(TestCases)

install(TARGETS hmw_cyclonedds
        LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR})
install(DIRECTORY ${PROJECT_SOURCE_DIR}/include/
        DESTINATION include)

get_property( hmw_cyclonedds_version GLOBAL PROPERTY hmw_cyclonedds_version )
set_property(
    TARGET hmw_cyclonedds
    PROPERTY VERSION ${hmw_cyclonedds_version}
)
target_compile_definitions(hmw_cyclonedds PRIVATE LIB_VERSION=\"Version:${hmw_cyclonedds_version}\")

