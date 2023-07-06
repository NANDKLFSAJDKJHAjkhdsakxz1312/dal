cmake_minimum_required(VERSION 3.10)
include(GNUInstallDirs)

project(HmwUnderlayMessage)

include_directories(${PROJECT_SOURCE_DIR})
include_directories(${PROJECT_SOURCE_DIR}/..)

# add_subdirectory(fastdds_UnderlayMessage)
# add_subdirectory(fastdds_UnderlayMessage_Compatible)
# add_subdirectory(greenstonedds_UnderlayMessage)
# add_subdirectory(cyclonedds_UnderlayMessage)
add_subdirectory(rticonnextdds_UnderlayMessage)


add_executable(hmw_message_test_underlaymessage
    hmw_message_test_underlaymessage.cpp
    HmwUnderlayMessage.cpp
)

target_link_libraries(hmw_message_test_underlaymessage gtest gtest_main pthread dl)

install(TARGETS hmw_message_test_underlaymessage
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}/hmw/hmw_message)



