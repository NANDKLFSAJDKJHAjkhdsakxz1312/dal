cmake_minimum_required(VERSION 3.10)
include(GNUInstallDirs)

project(rticonnextdds_UnderlayMessage)

include_directories(
    ${PROJECT_SOURCE_DIR}
	$ENV{NDDSHOME}/include
	$ENV{NDDSHOME}include/ndds
)
link_directories($ENV{RTI_LD_LIBRARY_PATH})

file(GLOB SRCS
    "${PROJECT_SOURCE_DIR}/*.cxx"
    "${PROJECT_SOURCE_DIR}/*.cpp"
    )

add_library(hmw_message_underlaymessage_rticonnextdds SHARED
    ${SRCS}
)

target_link_libraries(hmw_message_underlaymessage_rticonnextdds nddscpp nddsc nddscore)

install(TARGETS hmw_message_underlaymessage_rticonnextdds
        RUNTIME DESTINATION ${CMAKE_INSTALL_LIBDIR})