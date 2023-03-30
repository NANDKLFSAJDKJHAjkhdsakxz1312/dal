cmake_minimum_required(VERSION 3.5)

project(hmw_greenstonedds)

include_directories(${PROJECT_SOURCE_DIR}/include/hmw_greenstonedds
                    ${PROJECT_SOURCE_DIR}/include/greenstoneDDS/dcps
                    ${PROJECT_SOURCE_DIR}/include/greenstoneDDS/rtps
                    ${PROJECT_SOURCE_DIR}/utils
)

add_library(hmw_greenstonedds SHARED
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
    utils/ConfigParse.cpp)

# LINK_DIRECTORIES(${PROJECT_SOURCE_DIR}/lib/libgreenstone-DCPS.so)\
set(libgreenstone-DCPS ${PROJECT_SOURCE_DIR}/lib/libgreenstone-DCPS.so)

target_link_libraries(hmw_greenstonedds ${libgreenstone-DCPS} pthread)

add_subdirectory(test)
add_subdirectory(TestCases)
add_subdirectory(examples)

install(TARGETS hmw_greenstonedds
        LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR})
install(DIRECTORY ${PROJECT_SOURCE_DIR}/include/
        DESTINATION include)
