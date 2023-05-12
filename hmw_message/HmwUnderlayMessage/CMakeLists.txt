<<<<<<< HEAD
cmake_minimum_required(VERSION 3.10)
include(GNUInstallDirs)

project(HmwUnderlayMessage)

include_directories(${PROJECT_SOURCE_DIR})
include_directories(${PROJECT_SOURCE_DIR}/..)

add_subdirectory(fastdds_UnderlayMessage)
add_subdirectory(fastdds_UnderlayMessage_Compatible)
add_subdirectory(greenstonedds_UnderlayMessage)
add_subdirectory(cyclonedds_UnderlayMessage)


add_executable(HmwUnderlayMessage
    test.cpp
    HmwUnderlayMessage.cpp
)

target_link_libraries(HmwUnderlayMessage dl)


=======
cmake_minimum_required(VERSION 3.10)
include(GNUInstallDirs)

project(HmwUnderlayMessage)

include_directories(${PROJECT_SOURCE_DIR})
include_directories(${PROJECT_SOURCE_DIR}/..)

add_subdirectory(fastdds_UnderlayMessage)
add_subdirectory(fastdds_UnderlayMessage_Compatible)
add_subdirectory(greenstonedds_UnderlayMessage)
add_subdirectory(cyclonedds_UnderlayMessage)


add_executable(HmwUnderlayMessage
    test.cpp
    HmwUnderlayMessage.cpp
)

target_link_libraries(HmwUnderlayMessage dl)


>>>>>>> 832d2261d41fa9b7212648c80c078f5b621bdfe1
