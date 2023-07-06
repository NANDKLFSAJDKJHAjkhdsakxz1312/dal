cmake_minimum_required(VERSION 3.10)
include(GNUInstallDirs)

project(rticonnextdds_UnderlayMessage)

if(CMAKE_EXTRA_SYSTEM MATCHES QNX)
    add_definitions(-DRTI_QNX)
else()
    add_definitions(-DRTI_UNIX)
endif()

include_directories($ENV{NDDSHOME}/include)
include_directories($ENV{NDDSHOME}/include/ndds)
include_directories(${PROJECT_SOURCE_DIR})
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