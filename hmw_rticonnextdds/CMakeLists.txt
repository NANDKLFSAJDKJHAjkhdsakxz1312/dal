cmake_minimum_required(VERSION 3.10)

project(hmw_rticonnextdds)

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O0 -std=c++17")

if(CMAKE_EXTRA_SYSTEM MATCHES QNX)
    add_definitions(-DRTI_QNX)
else()
    add_definitions(-DRTI_UNIX)
endif()

include_directories($ENV{NDDSHOME}/include)
include_directories($ENV{NDDSHOME}/include/ndds)
include_directories(${PROJECT_SOURCE_DIR}/include)
link_directories($ENV{RTI_LD_LIBRARY_PATH})

add_library(hmw_rticonnextdds SHARED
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
    src/utils/ParticipantMonitor.cpp
    src/utils/EntityMappingManager.cpp
    src/config_manager/ConfigManager.cpp)

target_link_libraries(hmw_rticonnextdds 
    hmw_typesupport_rticonnextdds_depends hmw_utils nddscpp nddsc nddscore fastcdr pthread)

add_subdirectory(test)

install(TARGETS hmw_rticonnextdds
        LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR})
install(DIRECTORY ${PROJECT_SOURCE_DIR}/include/
        DESTINATION include)

get_property( hmw_rticonnextdds GLOBAL PROPERTY hmw_rticonnextdds_version )
set_property(
    TARGET hmw_rticonnextdds
    PROPERTY VERSION ${hmw_rticonnextdds_version}
)
target_compile_definitions(hmw_rticonnextdds PRIVATE LIB_VERSION=\"Version:${hmw_rticonnextdds_version}\")

