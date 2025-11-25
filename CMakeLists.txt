cmake_minimum_required(VERSION 3.10)

project(UDS_Simu)

# Set C++ standard properties, which is preferred over global variables
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)
set(CMAKE_CXX_EXTENSIONS OFF)

# Define the output directory for binaries
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# Initialize source list with the main entry point
set(PROJECT_SOURCES main.cpp)

# Add sources from the src subdirectory
add_subdirectory(src)

# Add the executable target
add_executable(${PROJECT_NAME} ${PROJECT_SOURCES})

# Add all necessary include directories for the target.
# This allows you to use #include "header.h" instead of #include "domain/header.h"
target_include_directories(${PROJECT_NAME} PUBLIC
    "${CMAKE_SOURCE_DIR}/include"
    "${CMAKE_SOURCE_DIR}/include/domain"
    "${CMAKE_SOURCE_DIR}/include/domain/data_types"
    "${CMAKE_SOURCE_DIR}/include/transport"
    "${CMAKE_SOURCE_DIR}/include/uds"
    "${CMAKE_SOURCE_DIR}/include/uds/services"
)

# --- Compiler-Specific Settings ---
if (MSVC)
    message(STATUS "Configuring for MSVC")
    # Settings for Microsoft Visual C++
    # /W4 is a good, strong warning level.
    target_compile_options(${PROJECT_NAME} PRIVATE /W4)
    # Link against the Windows Sockets library for networking
    target_link_libraries(${PROJECT_NAME} PRIVATE ws2_32)
else()
    # Settings for GCC/Clang (e.g., MinGW)
    target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra -Wpedantic)
endif()

# Note: Debug/Release flags like /Zi, -g, /O2, -O3 are now handled by
# CMake's default build type configurations, which is safer.

enable_testing()
# add_subdirectory(tests)
