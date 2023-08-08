cmake_minimum_required(VERSION 3.10)

project(RTICONNEXTDDS_ParticipantMonitor)

include_directories(${PROJECT_SOURCE_DIR}/../../include/utils)

add_executable(hmw_rticonnextdds_participant_monitor
    test_participant_monitor.cc
    ${PROJECT_SOURCE_DIR}/../../src/utils/ParticipantMonitor.cpp
)

target_link_libraries(hmw_rticonnextdds_participant_monitor hmw_rticonnextdds)

install(TARGETS
        hmw_rticonnextdds_participant_monitor
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}/hmw/rticonnext/TestCases/ParticipantMonitor)
