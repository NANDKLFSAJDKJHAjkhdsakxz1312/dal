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

set(libcyclonedds ~/zh/cyclonedds-0.10.3/cyclonedds-0.10.3/build/lib/libddsc.so.0.10.3)

target_link_libraries(hmw_cyclonedds_talker hmw hmw_cyclonedds ${libcyclonedds})
target_link_libraries(hmw_cyclonedds_listener hmw hmw_cyclonedds ${libcyclonedds})

install(TARGETS
        hmw_cyclonedds_talker hmw_cyclonedds_listener
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}/hmw/hmw_cyclonedds/TestCases/Helloworld)