cmake_minimum_required(VERSION 3.10)

project(CYCLONEDDS_ParticipantMonitor)

include_directories(../../include/utils)

add_executable(dal_cyclonedds_participant_monitor
    test_participant_monitor.cc
    ../../src/utils/ParticipantMonitor.cpp
    ../../src/utils/ParticipantGuidMap.cpp

)

target_link_libraries(dal_cyclonedds_participant_monitor dal ddsc)

install(TARGETS
        dal_cyclonedds_participant_monitor
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}/dal/dal_cyclonedds/TestCases/ParticipantMonitor)
