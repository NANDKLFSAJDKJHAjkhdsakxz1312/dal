cmake_minimum_required(VERSION 3.5)

project(HelloWorld)

add_executable(hmw_dds_talker
    test_talker.cc
    # HelloWorldPubSubTypes.cxx
    # HelloWorld.cxx
)
add_executable(hmw_dds_listener
    test_listener.cc
    # HelloWorldPubSubTypes.cxx
    # HelloWorld.cxx
)

target_link_libraries(hmw_dds_talker hmw fastcdr fastrtps hmw_fastdds)
target_link_libraries(hmw_dds_listener hmw fastcdr fastrtps hmw_fastdds)