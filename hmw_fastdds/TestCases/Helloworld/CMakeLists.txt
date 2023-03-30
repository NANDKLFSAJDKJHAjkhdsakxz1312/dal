cmake_minimum_required(VERSION 3.5)

project(HelloWorld)

add_executable(hmw_fastdds_talker
    test_talker.cc
    HelloWorld.cxx
    HelloWorldPubSubTypes.cxx
)
add_executable(hmw_fastdds_listener
    test_listener.cc
    HelloWorld.cxx
    HelloWorldPubSubTypes.cxx
)

target_link_libraries(hmw_fastdds_talker hmw hmw_fastdds fastcdr fastrtps)
target_link_libraries(hmw_fastdds_listener hmw hmw_fastdds fastcdr fastrtps)

install(TARGETS
        hmw_fastdds_talker hmw_fastdds_listener
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}/hmw_fastdds/TestCases/Helloworld)