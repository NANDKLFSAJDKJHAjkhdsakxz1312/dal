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

target_link_libraries(hmw_cyclonedds_talker hmw hmw_cyclonedds ${libcyclonedds})
target_link_libraries(hmw_cyclonedds_listener hmw hmw_cyclonedds ${libcyclonedds})

install(TARGETS
        hmw_cyclonedds_talker hmw_cyclonedds_listener
<<<<<<< HEAD
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}/hmw/hmw_cyclonedds/TestCases/Helloworld)
=======
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}/hmw_cyclonedds/TestCases/Helloworld)
>>>>>>> 832d2261d41fa9b7212648c80c078f5b621bdfe1
