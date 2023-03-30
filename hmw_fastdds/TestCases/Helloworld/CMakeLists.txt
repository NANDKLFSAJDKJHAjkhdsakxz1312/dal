cmake_minimum_required(VERSION 3.5)

project(HelloWorld)

add_executable(hmw_fastdds_talker
    test_talker.cc
)
add_executable(hmw_fastdds_listener
    test_listener.cc
)

target_link_libraries(hmw_fastdds_talker hmw fastcdr fastrtps hmw_fastdds)
target_link_libraries(hmw_fastdds_listener hmw fastcdr fastrtps hmw_fastdds)

install(TARGETS
        hmw_fastdds_talker hmw_fastdds_listener
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}/hmw_fastdds/TestCases/Helloworld)