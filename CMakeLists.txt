# Stolen from: https://github.com/Fleeym/jukebox/blob/main/CMakeLists.txt
cmake_minimum_required(VERSION 3.21.0)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if("${CMAKE_SYSTEM_NAME}" STREQUAL "iOS" OR IOS)
  set(CMAKE_OSX_ARCHITECTURES "arm64")
else()
  set(CMAKE_OSX_ARCHITECTURES "arm64;x86_64")
endif()

set(CMAKE_CXX_VISIBILITY_PRESET hidden)

if(APPLE)
  set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
endif()

project(LevelLink VERSION 2.0.0)

file(GLOB SOURCES
    src/core/*.cpp
    src/hooks/*.cpp
    src/ui/*.cpp
    src/utils/*.cpp
    src/*.cpp
)

add_library(${PROJECT_NAME} SHARED ${SOURCES})
target_include_directories(${PROJECT_NAME} PUBLIC jukebox)


if(NOT DEFINED ENV{GEODE_SDK})
  message(FATAL_ERROR "Unable to find Geode SDK! Please define GEODE_SDK environment variable to point to Geode")
else()
  message(STATUS "Found Geode: $ENV{GEODE_SDK}")
endif()

set(GEODE_SET_TARGET_AS_SYSTEM ON)

add_subdirectory($ENV{GEODE_SDK} ${CMAKE_CURRENT_BINARY_DIR}/geode)

target_link_libraries(${PROJECT_NAME} geode-sdk)
setup_geode_mod(${PROJECT_NAME})