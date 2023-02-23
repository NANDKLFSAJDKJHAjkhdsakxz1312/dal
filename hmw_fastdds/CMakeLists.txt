cmake_minimum_required(VERSION 3.5)

project(hmw_fastdds)

include_directories(${PROJECT_SOURCE_DIR}/include)

add_library(hmw_fastdds SHARED
    src/HelloWorld.cxx
    src/HelloWorldPubSubTypes.cxx
    src/hmw.cpp
    src/domain_participant.cpp
    src/topic.cpp
    src/publisher.cpp
    src/subscriber.cpp
    src/status_convert.cpp
    src/statusmask_convert.cpp
    src/qos_convert.cpp
    src/data_convert.cpp
    src/sample_info_convert.cpp
    src/ret_type_convert.cpp
    src/instance_handle_convert.cpp)

target_link_libraries(hmw_fastdds fastrtps)

add_subdirectory(test)
