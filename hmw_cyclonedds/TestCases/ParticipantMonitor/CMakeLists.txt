cmake_minimum_required(VERSION 3.10)

project(ParticipantMonitor)

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O0 -std=c++17")

include_directories(../../include/utils)

add_executable(hmw_cyclonedds_participant_monitor
    test_monitor.cc
    ../../src/utils/ParticipantMonitor.cpp
)

target_link_libraries(hmw_cyclonedds_participant_monitor hmw ddsc)

install(TARGETS
        hmw_cyclonedds_participant_monitor
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}/hmw/hmw_cyclonedds/TestCases/ParticipantMonitor)
