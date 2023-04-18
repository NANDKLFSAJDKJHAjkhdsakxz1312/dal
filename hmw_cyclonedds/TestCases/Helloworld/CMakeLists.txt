cmake_minimum_required(VERSION 3.10)

project(HelloWorld)

add_executable(hmw_cyclonedds_talker
    test_talker.cc
    HelloWorld.cxx
    HelloWorldPubSubTypes.cxx
)
add_executable(hmw_cyclonedds_listener
    test_listener.cc
    HelloWorld.cxx
    HelloWorldPubSubTypes.cxx
)

target_link_libraries(hmw_cyclonedds_talker hmw hmw_cyclonedds fastcdr fastrtps)
target_link_libraries(hmw_cyclonedds_listener hmw hmw_cyclonedds fastcdr fastrtps)

install(TARGETS
        hmw_cyclonedds_talker hmw_cyclonedds_listener
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}/hmw_cyclonedds/TestCases/Helloworld)