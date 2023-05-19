cmake_minimum_required(VERSION 3.10)

project(ParticipantMonitor)

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O0 -std=c++17")

include_directories(../../include/utils)

add_executable(hmw_cyclonedds_monitor
    test_monitor.cc
    ../../src/utils/ParticipantMonitor.cpp
    ../../src/utils/DiscoveryMessage.c
)

target_link_libraries(hmw_cyclonedds_monitor hmw ddsc hmw_cyclonedds)

install(TARGETS
        hmw_cyclonedds_talker hmw_cyclonedds_listener
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}/hmw_cyclonedds/TestCases/Helloworld)