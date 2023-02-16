cmake_minimum_required(VERSION 3.5)

project(hmw_fastdds)

add_library(hmw_fastdds SHARED
    src/HelloWorld.cxx
    src/HelloWorldPubSubTypes.cxx
    src/hmw.cpp
    src/domain_participant.cpp
    src/topic.cpp
    src/publisher.cpp
    src/subscriber.cpp)

target_link_libraries(hmw_fastdds fastrtps)

add_subdirectory(test)
