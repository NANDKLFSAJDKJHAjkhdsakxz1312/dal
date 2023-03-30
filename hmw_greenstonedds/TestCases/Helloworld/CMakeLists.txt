cmake_minimum_required(VERSION 3.5)

project(HelloWorld)

add_executable(hmw_greenstonedds_talker
    HelloWorld.cpp
    HelloWorldTopicDataType.cpp
    test_talker.cc
)
add_executable(hmw_greenstonedds_listener
    HelloWorld.cpp
    HelloWorldTopicDataType.cpp
    test_listener.cc
)

target_link_libraries(hmw_greenstonedds_talker hmw hmw_greenstonedds)
target_link_libraries(hmw_greenstonedds_listener hmw hmw_greenstonedds)

# install(TARGETS
#         hmw_greenstonedds_talker hmw_greenstonedds_listener
#         RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}/hmw_greenstonedds/TestCases/Helloworld)
