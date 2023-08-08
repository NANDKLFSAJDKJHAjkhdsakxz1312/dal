cmake_minimum_required(VERSION 3.10)

project(CYCLONEDDS_ParticipantMonitor)

include_directories(../../include/utils)

add_executable(hmw_cyclonedds_participant_monitor
    test_participant_monitor.cc
    ../../src/utils/ParticipantMonitor.cpp
)

target_link_libraries(hmw_cyclonedds_participant_monitor hmw ddsc)

install(TARGETS
        hmw_cyclonedds_participant_monitor
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}/hmw/hmw_cyclonedds/TestCases/ParticipantMonitor)
