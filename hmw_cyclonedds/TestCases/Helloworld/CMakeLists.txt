cmake_minimum_required(VERSION 3.10)

project(HelloWorld)

add_executable(hmw_cyclonedds_talker
    test_talker.cc
    HelloWorldData.c
)
add_executable(hmw_cyclonedds_listener
    test_listener.cc
    HelloWorldData.c
)

target_link_libraries(hmw_cyclonedds_talker hmw ddsc hmw_cyclonedds)
target_link_libraries(hmw_cyclonedds_listener hmw ddsc hmw_cyclonedds)

install(TARGETS
        hmw_cyclonedds_talker hmw_cyclonedds_listener
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}/hmw_cyclonedds/TestCases/Helloworld)