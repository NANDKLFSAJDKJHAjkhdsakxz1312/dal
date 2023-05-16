cmake_minimum_required(VERSION 3.5)

project(hmw_greenstonedds)

include_directories(
    ${PROJECT_SOURCE_DIR}/include
	$ENV{PKG_CONFIG_SYSROOT_DIR}/usr/include/greenstoneDDS
	$ENV{PKG_CONFIG_SYSROOT_DIR}/usr/include/greenstoneDDS/dcps
	$ENV{PKG_CONFIG_SYSROOT_DIR}/usr/include/greenstoneDDS/rtps
)

add_library(hmw_greenstonedds SHARED
    src/hmw/version.cpp
    src/hmw/identifier.cpp
    src/hmw/config_loader.cpp
    src/hmw/utils.c
    src/hmw/allocator.c
    src/hmw_entity/domain_participant.cpp
    src/hmw_entity/topic.cpp
    src/hmw_entity/publisher.cpp
    src/hmw_entity/subscriber.cpp
    src/converter/StatusConverter.cpp
    src/converter/StatusMaskConverter.cpp
    src/converter/LocatorKindConverter.cpp
    src/converter/QosConverter.cpp
    src/converter/DataConverter.cpp
    src/converter/SampleInfoConverter.cpp
    src/converter/RetTypeConverter.cpp
    src/converter/InstanceHandleConverter.cpp
    src/converter/GuidConverter.cpp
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
    src/utils/ConfigParse.cpp)

target_link_libraries(hmw_greenstonedds libgreenstone-DCPS.so pthread)

add_subdirectory(test)
add_subdirectory(examples)

install(TARGETS hmw_greenstonedds
        LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR})
install(DIRECTORY ${PROJECT_SOURCE_DIR}/include/
        DESTINATION include)

get_property( hmw_greenstonedds_version GLOBAL PROPERTY hmw_greenstonedds_version )
set_property(
    TARGET hmw_greenstonedds
    PROPERTY VERSION ${hmw_greenstonedds_version}
)
target_compile_definitions(hmw_greenstonedds PRIVATE LIB_VERSION=\"Version:${hmw_greenstonedds_version}\")
