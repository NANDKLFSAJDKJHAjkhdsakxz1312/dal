cmake_minimum_required(VERSION 3.5)

project(hmw-fastdds-test)

include_directories(${PROJECT_SOURCE_DIR}/test_resource/rosidl_generator_cpp)

add_executable(hmw_fastdds_test_convert_statusmask
    test_convert_statusmask.cc)

add_executable(hmw_fastdds_test_convert_status
    test_convert_status.cc)

add_executable(hmw_fastdds_test_convert_qos
    test_convert_qos.cc)

add_executable(hmw_fastdds_test_convert_ret_type
    test_convert_ret_type.cc)

add_executable(hmw_fastdds_test_convert_instance_handle
    test_convert_instance_handle.cc)

add_executable(hmw_fastdds_test_domain_participant
    test_domain_participant.cc)

add_executable(hmw_fastdds_test_publisher
    test_publisher.cc)

add_executable(hmw_fastdds_test_subscriber
    test_subscriber.cc)

add_executable(hmw_fastdds_test_convert_sample_info
    test_convert_sample_info.cc)

add_executable(hmw_fastdds_test_convert_guid
    test_convert_guid.cc)

add_executable(hmw_fastdds_test_convert_write_params
    ${PROJECT_SOURCE_DIR}/../src/converter/GuidConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/WriteParamsConverter.cpp
    test_convert_write_params.cc)

add_executable(hmw_fastdds_test_log
    test_log.cc)

add_executable(hmw_fastdds_test_identifier
    ${PROJECT_SOURCE_DIR}/../src/hmw/identifier.cpp
    test_identifier.cc)

add_executable(hmw_fastdds_test_config_loader
    ${PROJECT_SOURCE_DIR}/test_resource/HelloWorld.cxx
    ${PROJECT_SOURCE_DIR}/test_resource/HelloWorldPubSubTypes.cxx
    test_config_loader.cc)

set(test_libs gtest gtest_main pthread)
set(rosidl_libs hmw_typesupport_fastdds_depends hmw_utils)

target_link_libraries(hmw_fastdds_test_convert_statusmask ${test_libs} hmw_fastdds)
target_link_libraries(hmw_fastdds_test_convert_status ${test_libs} hmw_fastdds)
target_link_libraries(hmw_fastdds_test_convert_qos ${test_libs} hmw_fastdds tinyxml2)
target_link_libraries(hmw_fastdds_test_convert_ret_type ${test_libs} hmw_fastdds)
target_link_libraries(hmw_fastdds_test_convert_instance_handle ${test_libs} hmw_fastdds)
target_link_libraries(hmw_fastdds_test_convert_sample_info ${test_libs} hmw_fastdds)
target_link_libraries(hmw_fastdds_test_convert_guid ${test_libs} hmw_fastdds tinyxml2 ${rosidl_libs})
target_link_libraries(hmw_fastdds_test_convert_write_params ${test_libs} hmw_fastdds)
target_link_libraries(hmw_fastdds_test_domain_participant ${test_libs} hmw_fastdds fastcdr tinyxml2 ${rosidl_libs})
target_link_libraries(hmw_fastdds_test_publisher ${test_libs} hmw_fastdds fastcdr tinyxml2 ${rosidl_libs})
target_link_libraries(hmw_fastdds_test_subscriber ${test_libs} hmw_fastdds fastcdr tinyxml2 ${rosidl_libs})
target_link_libraries(hmw_fastdds_test_log ${test_libs})
target_link_libraries(hmw_fastdds_test_identifier ${test_libs} hmw_fastdds)
target_link_libraries(hmw_fastdds_test_config_loader ${test_libs} hmw_fastdds  fastcdr tinyxml2)

install(TARGETS
        hmw_fastdds_test_convert_statusmask hmw_fastdds_test_convert_status
        hmw_fastdds_test_convert_qos hmw_fastdds_test_convert_ret_type
        hmw_fastdds_test_convert_instance_handle hmw_fastdds_test_convert_sample_info
        hmw_fastdds_test_convert_guid hmw_fastdds_test_convert_write_params
        hmw_fastdds_test_domain_participant hmw_fastdds_test_publisher
        hmw_fastdds_test_subscriber hmw_fastdds_test_log
        hmw_fastdds_test_identifier hmw_fastdds_test_config_loader
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}/hmw/hmw_fastdds/test)
install(DIRECTORY ./test_resource/
        DESTINATION ${CMAKE_INSTALL_BINDIR}/hmw/hmw_fastdds/test
        FILES_MATCHING PATTERN "*.xml")