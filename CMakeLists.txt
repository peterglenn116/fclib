cmake_minimum_required(VERSION 4.4)
project(fclib)

set(CMAKE_CXX_STANDARD 23)

# Allows users to set the path in CLion's CMake GUI without editing CMakeLists.txt
set(MAIN_APP_INCLUDE_DIR "" CACHE PATH "Path to flagcalc's include directory")

add_compile_definitions("LONGINT=long int")

if(NOT EXISTS "${MAIN_APP_INCLUDE_DIR}/PluginAPI.h")
    message(FATAL_ERROR "Set MAIN_APP_INCLUDE_DIR to the folder containing PluginAPI.h")
endif()

# 1. Where to find MainApp's headers (set in CLion CMake options)
set(MAIN_APP_INCLUDE_DIR "" CACHE PATH "Path to flagcalc include directory")

# 2. Where MainApp looks for plugins at runtime (set in CLion CMake options)
set(MAIN_APP_PLUGIN_DIR "${CMAKE_BINARY_DIR}/plugins" CACHE PATH "Output folder for compiled plugin")

if(NOT EXISTS "${MAIN_APP_INCLUDE_DIR}/PluginAPI.h")
    message(FATAL_ERROR "Set MAIN_APP_INCLUDE_DIR to the folder containing PluginAPI.h")
endif()

add_library(fclib SHARED library.cpp)

target_include_directories(fclib PRIVATE "${MAIN_APP_INCLUDE_DIR}")

# Automatically output the built .dll/.so/.dylib into the main app's plugins/ folder
set_target_properties(fclib PROPERTIES
        LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/plugins"
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/plugins" # Needed for .dll on Windows
)

target_include_directories(fclib PRIVATE "${MAIN_APP_INCLUDE_DIR}")

# Output the compiled .dll / .so / .dylib straight into MainApp's plugins folder
set_target_properties(fclib PROPERTIES
        LIBRARY_OUTPUT_DIRECTORY "${MAIN_APP_PLUGIN_DIR}"
        RUNTIME_OUTPUT_DIRECTORY "${MAIN_APP_PLUGIN_DIR}" # Required for .dll on Windows
)
