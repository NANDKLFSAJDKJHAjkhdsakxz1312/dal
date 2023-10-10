cmake_minimum_required(VERSION 3.5)

project(dal_greenstonedds)

include_directories(
    ${PROJECT_SOURCE_DIR}/include
	$ENV{PKG_CONFIG_SYSROOT_DIR}/usr/include/greenstoneDDS
	$ENV{PKG_CONFIG_SYSROOT_DIR}/usr/include/greenstoneDDS/dcps
	$ENV{PKG_CONFIG_SYSROOT_DIR}/usr/include/greenstoneDDS/rtps
)

add_library(dal_greenstonedds SHARED
    src/dal/version.cpp
    src/dal/identifier.cpp
    src/dal/config_loader.cpp
    src/dal/utils.c
    src/dal/allocator.c
    src/dal_entity/domain_participant.cpp
    src/dal_entity/topic.cpp
    src/dal_entity/publisher.cpp
    src/dal_entity/subscriber.cpp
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
    src/entity_impl/DalDomainParticipantImpl.cpp
    src/entity_impl/DalPublisherImpl.cpp
    src/entity_impl/DalSubscriberImpl.cpp
    src/entity_impl/DalTopicImpl.cpp
    src/entity_impl/DalDataWriterImpl.cpp
    src/entity_impl/DalDataReaderImpl.cpp
    src/rtps/Guid.cpp
    src/utils/StringUtils.cpp
    src/utils/ConfigParse.cpp)

target_link_libraries(dal_greenstonedds libgreenstone-DCPS.so pthread)

add_subdirectory(test)
add_subdirectory(examples)

install(TARGETS dal_greenstonedds
        LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR})
install(DIRECTORY ${PROJECT_SOURCE_DIR}/include/
        DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

get_property( dal_greenstonedds_version GLOBAL PROPERTY dal_greenstonedds_version )
set_property(
    TARGET dal_greenstonedds
    PROPERTY VERSION ${dal_greenstonedds_version}
)
target_compile_definitions(dal_greenstonedds PRIVATE LIB_VERSION=\"Version:${dal_greenstonedds_version}\")
