cmake_minimum_required(VERSION 3.5)

project(hmw_fastdds)

find_package(tinyxml2 REQUIRED)

include_directories(${PROJECT_SOURCE_DIR}/include)

add_library(hmw_fastdds SHARED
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
    src/converter/QosConverter.cpp
    src/converter/DataConverter.cpp
    src/converter/SampleInfoConverter.cpp
    src/converter/RetTypeConverter.cpp
    src/converter/InstanceHandleConverter.cpp
    src/converter/GuidConverter.cpp
    src/converter/WriteParamsConverter.cpp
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
    src/utils/EntityMappingManager.cpp
    src/rtps/Guid.cpp
    src/rtps/GuidUtils.cpp
    src/config_manager/ConfigManager.cpp)

include_directories(
    ${PROJECT_SOURCE_DIR}/../hmw_msg/include/rcutils
    ${PROJECT_SOURCE_DIR}/../hmw_msg/include/rcpputils
    ${PROJECT_SOURCE_DIR}/../hmw_msg/include/rosidl
    ${PROJECT_SOURCE_DIR}/../hmw_msg/include/rosidl/rosidl_runtime_cpp
    ${PROJECT_SOURCE_DIR}/../hmw_msg/include/rosidl_typesupport
    ${PROJECT_SOURCE_DIR}/../hmw_msg/include/rosidl_typesupport_interface
    ${PROJECT_SOURCE_DIR}/../hmw_msg/include/rosidl_typesupport_fastrtps
    ${PROJECT_SOURCE_DIR}/../hmw_msg/include/rosidl_typesupport_introspection
    ${PROJECT_SOURCE_DIR}/../hmw_msg/include/rmw
    ${PROJECT_SOURCE_DIR}/../hmw_msg/include/rmw_fastrtps
    ${PROJECT_SOURCE_DIR}/../hmw_msg/include/rmw_fastrtps/rmw_fastrtps_cpp)

target_link_libraries(hmw_fastdds PUBLIC 
    hmw_typesupport_fastdds_depends hmw_utils fastrtps tinyxml2 dl)

add_subdirectory(test)

install(TARGETS hmw_fastdds
        LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR})
install(DIRECTORY ${PROJECT_SOURCE_DIR}/include/
        DESTINATION include)

get_property( hmw_fastdds_version GLOBAL PROPERTY hmw_fastdds_version )
set_property(
    TARGET hmw_fastdds
    PROPERTY VERSION ${hmw_fastdds_version}
)
target_compile_definitions(hmw_fastdds PRIVATE LIB_VERSION=\"Version:${hmw_fastdds_version}\")
