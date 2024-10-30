cmake_minimum_required(VERSION 3.5)

project(dal-fastdds-test)

include_directories(${PROJECT_SOURCE_DIR})
include_directories(${PROJECT_SOURCE_DIR}/dalidl_generator_cpp)

add_executable(dal_fastdds_test_convert_statusmask
    test_convert_statusmask.cc)

add_executable(dal_fastdds_test_convert_status
    test_convert_status.cc)

add_executable(dal_fastdds_test_convert_qos
    test_convert_qos.cc)

add_executable(dal_fastdds_test_convert_ret_type
    test_convert_ret_type.cc)

add_executable(dal_fastdds_test_convert_instance_handle
    test_convert_instance_handle.cc)

add_executable(dal_fastdds_test_domain_participant
    test_domain_participant.cc)

add_executable(dal_fastdds_test_publisher
    test_publisher.cc)

add_executable(dal_fastdds_test_subscriber
    test_subscriber.cc)

add_executable(dal_fastdds_test_convert_sample_info
    test_convert_sample_info.cc)

add_executable(dal_fastdds_test_convert_guid
    test_convert_guid.cc)

add_executable(dal_fastdds_test_convert_write_params
    ${PROJECT_SOURCE_DIR}/../src/converter/GuidConverter.cpp
    ${PROJECT_SOURCE_DIR}/../src/converter/WriteParamsConverter.cpp
    test_convert_write_params.cc)

add_executable(dal_fastdds_test_log
    test_log.cc)

add_executable(dal_fastdds_test_identifier
    ${PROJECT_SOURCE_DIR}/../src/dal/identifier.cpp
    test_identifier.cc)

add_executable(dal_fastdds_test_config_loader
    ${PROJECT_SOURCE_DIR}/test_resource/HelloWorld.cxx
    ${PROJECT_SOURCE_DIR}/test_resource/HelloWorldPubSubTypes.cxx
    test_config_loader.cc)

set(test_libs gtest gtest_main pthread)
set(dalidl_libs dal_typesupport_fastdds_depends dal_utils)

target_link_libraries(dal_fastdds_test_convert_statusmask ${test_libs} dal_fastdds)
target_link_libraries(dal_fastdds_test_convert_status ${test_libs} dal_fastdds)
target_link_libraries(dal_fastdds_test_convert_qos ${test_libs} dal_fastdds tinyxml2)
target_link_libraries(dal_fastdds_test_convert_ret_type ${test_libs} dal_fastdds)
target_link_libraries(dal_fastdds_test_convert_instance_handle ${test_libs} dal_fastdds)
target_link_libraries(dal_fastdds_test_convert_sample_info ${test_libs} dal_fastdds)
target_link_libraries(dal_fastdds_test_convert_guid ${test_libs} dal_fastdds tinyxml2 ${dalidl_libs})
target_link_libraries(dal_fastdds_test_convert_write_params ${test_libs} dal_fastdds)
target_link_libraries(dal_fastdds_test_domain_participant ${test_libs} dal dal_fastdds fastcdr tinyxml2 ${dalidl_libs})
target_link_libraries(dal_fastdds_test_publisher ${test_libs} dal dal_fastdds fastcdr tinyxml2 ${dalidl_libs})
target_link_libraries(dal_fastdds_test_subscriber ${test_libs} dal dal_fastdds fastcdr tinyxml2 ${dalidl_libs})
target_link_libraries(dal_fastdds_test_log ${test_libs})
target_link_libraries(dal_fastdds_test_identifier ${test_libs} dal_fastdds)
target_link_libraries(dal_fastdds_test_config_loader ${test_libs} dal dal_fastdds fastcdr tinyxml2)

install(TARGETS
        dal_fastdds_test_convert_statusmask dal_fastdds_test_convert_status
        dal_fastdds_test_convert_qos dal_fastdds_test_convert_ret_type
        dal_fastdds_test_convert_instance_handle dal_fastdds_test_convert_sample_info
        dal_fastdds_test_convert_guid dal_fastdds_test_convert_write_params
        dal_fastdds_test_domain_participant dal_fastdds_test_publisher
        dal_fastdds_test_subscriber dal_fastdds_test_log
        dal_fastdds_test_identifier dal_fastdds_test_config_loader
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}/dal/dal_fastdds/test)
install(DIRECTORY ./test_resource/
        DESTINATION ${CMAKE_INSTALL_BINDIR}/dal/dal_fastdds/test
        FILES_MATCHING
        PATTERN "*.xml"
        PATTERN "*.sh")