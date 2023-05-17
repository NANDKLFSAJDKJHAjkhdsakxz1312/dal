cmake_minimum_required(VERSION 3.10)

project(ParticipantMonitor)

add_executable(hmw_cyclonedds_monitor
    test_monitor.cc
)

target_link_libraries(hmw_cyclonedds_monitor hmw hmw_cyclonedds ddsc)

install(TARGETS
        hmw_cyclonedds_monitor
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}/hmw/hmw_cyclonedds/TestCases/ParticipantMonitor)