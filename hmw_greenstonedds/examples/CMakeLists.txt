# CMake Minumum Version
CMAKE_MINIMUM_REQUIRED(VERSION 3.5)

# Set project name and executable name
PROJECT(HelloWorld)
SET(EXE_NAME TestHelloWorld)

# Specify c++ standard and compiler
if (CMAKE_EXTRA_SYSTEM MATCHES "QNX")
    SET(CMAKE_CXX_STANDARD 14)
else()
    SET(CMAKE_CXX_STANDARD 17)
endif()

SET(CMAKE_CXX_STANDARD_REQUIRED True)
# SET(CMAKE_CXX_COMPILER aarch64-linux-gnu-g++)

if (CMAKE_BUILT_TYPE MATCHES "Debug")
    SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O0 -ggdb" )
endif()

# Add directories of header files
INCLUDE_DIRECTORIES("${PROJECT_SOURCE_DIR}/../include" 
                    "${PROJECT_SOURCE_DIR}/../include/greenstoneDDS/dcps" 
                    "${PROJECT_SOURCE_DIR}/../include/greenstoneDDS/rtps"
                    "${PROJECT_SOURCE_DIR}/../utils")

# Look up source files
AUX_SOURCE_DIRECTORY(${PROJECT_SOURCE_DIR} DIR_SRCS)
AUX_SOURCE_DIRECTORY(${PROJECT_SOURCE_DIR}/../utils UTILS_SRCS)
SET(PROJECT_SRCS
    ${DIR_SRCS}
    ${UTILS_SRCS}
)

# Add link directories including .so libraries
LINK_DIRECTORIES(${PROJECT_SOURCE_DIR}/../lib)

# Set executable
ADD_EXECUTABLE(${EXE_NAME} ${PROJECT_SRCS})

# Target link libraries
TARGET_LINK_LIBRARIES(${EXE_NAME} greenstone-DCPS pthread)

# Set directory of the executable
# SET_TARGET_PROPERTIES(${EXE_NAME} PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${PROJECT_SOURCE_DIR}")

install(TARGETS ${EXE_NAME}
        LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR})
