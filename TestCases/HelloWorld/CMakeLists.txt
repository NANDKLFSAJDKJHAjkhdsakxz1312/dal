cmake_minimum_required(VERSION 3.5)

project(HelloWorld)

add_executable(dal_testcase_talker
    test_talker.cc
)
add_executable(dal_testcase_listener
    test_listener.cc
)
add_executable(test_dmabufheap_talker
    test_dmabufheap_talker.cc
)
add_executable(test_dmabufheap_listener
    test_dmabufheap_listener.cc
)
add_executable(dal_testcase_inner_proc_pubsub
    test_inner_proc_pubsub.cc
)

target_link_libraries(dal_testcase_talker dal )
target_link_libraries(dal_testcase_listener dal )
target_link_libraries(test_dmabufheap_talker dal )
target_link_libraries(test_dmabufheap_listener dal )
target_link_libraries(dal_testcase_inner_proc_pubsub dal )

message(warning ${PROJECT_SOURCE_DIR}/dalidl_generator_cpp)

target_include_directories(dal_testcase_talker PUBLIC 
    ${PROJECT_SOURCE_DIR}/dalidl_generator_cpp
)
    
target_include_directories(dal_testcase_listener PUBLIC 
    ${PROJECT_SOURCE_DIR}/dalidl_generator_cpp
)

target_include_directories(test_dmabufheap_talker PUBLIC 
    ${PROJECT_SOURCE_DIR}/dalidl_generator_cpp
)
    
target_include_directories(test_dmabufheap_listener PUBLIC 
    ${PROJECT_SOURCE_DIR}/dalidl_generator_cpp
)

target_include_directories(dal_testcase_inner_proc_pubsub PUBLIC
    ${PROJECT_SOURCE_DIR}/dalidl_generator_cpp
)

install(TARGETS
        dal_testcase_talker dal_testcase_listener dal_testcase_inner_proc_pubsub
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}/examples/bst-hanhai-dal-demo)
install(DIRECTORY ./conf
        DESTINATION ${CMAKE_INSTALL_BINDIR}/examples/bst-hanhai-dal-demo)
