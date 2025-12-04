cmake_minimum_required(VERSION 3.15)

# Project name and version
project(AoC2025 VERSION 1.0.0 LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Set build type if not specified
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

# Compiler flags
set(CMAKE_CXX_FLAGS_DEBUG "-g -O0 -Wall -Wextra -Wpedantic")
set(CMAKE_CXX_FLAGS_RELEASE "-O3 -DNDEBUG")

# Include directories
set(SOURCE_DIR ${PROJECT_SOURCE_DIR}/src)
set(INCLUDE_DIR ${PROJECT_SOURCE_DIR}/include)
set(DATA_DIR ${PROJECT_SOURCE_DIR}/data)

# Source files
file(GLOB_RECURSE SOURCES
    "${SOURCE_DIR}/*.cpp"
    "${SOURCE_DIR}/*.cc"
    "${SOURCE_DIR}/*.cxx"
)

# Header files (optional, for IDE support)
file(GLOB_RECURSE HEADERS
    "${INCLUDE_DIR}/*.h"
    "${INCLUDE_DIR}/*.hpp"
    "${INCLUDE_DIR}/*.hxx"
)

# Data files to be copied
file(GLOB_RECURSE DATA_FILES
    "${DATA_DIR}/*.txt"
    "${DATA_DIR}/*.json"
    "${DATA_DIR}/*.csv"
    "${DATA_DIR}/*.xml"
    "${DATA_DIR}/*.dat"
)

# Display found files
list(LENGTH SOURCES SOURCE_COUNT)
message(STATUS "Found ${SOURCE_COUNT} source file(s):")
foreach(SOURCE_FILE ${SOURCES})
    message(STATUS "  - ${SOURCE_FILE}")
endforeach()

if(HEADERS)
    list(LENGTH HEADERS HEADER_COUNT)
    message(STATUS "Found ${HEADER_COUNT} header file(s):")
    foreach(HEADER_FILE ${HEADERS})
        message(STATUS "  - ${HEADER_FILE}")
    endforeach()
endif()

# Check if source files were found
if(NOT SOURCES)
    message(FATAL_ERROR "No source files found in ${SOURCE_DIR}!")
endif()

# Create executable
add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS})

# Set include directories for the target
target_include_directories(${PROJECT_NAME} 
    PRIVATE ${INCLUDE_DIR}
    PRIVATE ${SOURCE_DIR}
)

# Create data directory in build folder
file(MAKE_DIRECTORY ${CMAKE_BINARY_DIR}/data)

# Copy all data files to build directory
if(DATA_FILES)
    foreach(DATA_FILE ${DATA_FILES})
        # Get relative path
        file(RELATIVE_PATH REL_PATH ${DATA_DIR} ${DATA_FILE})
        get_filename_component(REL_DIR ${REL_PATH} DIRECTORY)
        
        # Create subdirectory if needed
        if(REL_DIR)
            file(MAKE_DIRECTORY ${CMAKE_BINARY_DIR}/data/${REL_DIR})
        endif()
        
        # Copy file
        configure_file(${DATA_FILE} ${CMAKE_BINARY_DIR}/data/${REL_PATH} COPYONLY)
    endforeach()
    message(STATUS "Copied ${CMAKE_MATCH_COUNT} data files")
else()
    message(STATUS "No data files found in ${DATA_DIR}")
endif()

# Custom target to update data files (runs every build)
add_custom_target(sync_data ALL
    COMMAND ${CMAKE_COMMAND} -E copy_directory ${DATA_DIR} ${CMAKE_BINARY_DIR}/data
    COMMENT "Synchronizing data files"
)

# Link libraries (if needed)
# target_link_libraries(${PROJECT_NAME} PRIVATE some_library)

# Installation rules
install(TARGETS ${PROJECT_NAME} DESTINATION bin)

# Install data directories
if(EXISTS ${DATA_DIR})
    install(DIRECTORY ${DATA_DIR}/ DESTINATION share/${PROJECT_NAME}/data)
endif()

# Optional: Add subdirectories for modular projects
# add_subdirectory(src)
# add_subdirectory(tests)

# Optional: Enable testing
# enable_testing()
# add_subdirectory(tests)

# Print build summary
message(STATUS "================================")
message(STATUS "Project: ${PROJECT_NAME} v${PROJECT_VERSION}")
message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "C++ standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "Compiler: ${CMAKE_CXX_COMPILER_ID}")
list(LENGTH SOURCES SOURCE_COUNT)
message(STATUS "Source files: ${SOURCE_COUNT}")
message(STATUS "Source directory: ${SOURCE_DIR}")
message(STATUS "Include directory: ${INCLUDE_DIR}")
message(STATUS "Data directory: ${DATA_DIR}")
message(STATUS "================================")