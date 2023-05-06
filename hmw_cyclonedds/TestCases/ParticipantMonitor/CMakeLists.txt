cmake_minimum_required(VERSION 3.10)

project(ParticipantMonitor)

add_executable(hmw_cyclonedds_monitor
    test_monitor.cc
)

target_link_libraries(hmw_cyclonedds_monitor hmw hmw_cyclonedds ${libcyclonedds})

install(TARGETS
        hmw_cyclonedds_talker hmw_cyclonedds_listener
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}/hmw_cyclonedds/TestCases/Helloworld)