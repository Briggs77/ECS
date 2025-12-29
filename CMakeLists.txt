cmake_minimum_required(VERSION 3.16)

# Project name is supplied from the build script as -DECS_PROJECT_NAME=ecs
if(NOT DEFINED ECS_PROJECT_NAME)
    set(ECS_PROJECT_NAME "ecs")
endif()

project(${ECS_PROJECT_NAME} LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Put all built artifacts (exe, lib, dll) in <repo>/bin/<Config>
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY  ${PROJECT_SOURCE_DIR}/bin/$<CONFIG>)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY  ${PROJECT_SOURCE_DIR}/bin/$<CONFIG>)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY  ${PROJECT_SOURCE_DIR}/bin/$<CONFIG>)

# 1) Core ECS library from src/ + include/
file(GLOB_RECURSE ECS_SOURCES src/*.cpp)

if(NOT ECS_SOURCES)
    message(FATAL_ERROR "No source files found in src/. Add at least one .cpp to src/.")
endif()

# Build the ECS library (name will be "ecs" if ECS_PROJECT_NAME=ecs)
add_library(${PROJECT_NAME} STATIC ${ECS_SOURCES})

target_include_directories(${PROJECT_NAME}
    PUBLIC
        ${PROJECT_SOURCE_DIR}/include
)

# 2) Optional test executable (main.exe) linked against the ECS lib
option(BUILD_TEST "Build test executable" ON)

if(BUILD_TEST)
    # Grab all test sources from tests/
    file(GLOB_RECURSE TEST_SOURCES
        ${PROJECT_SOURCE_DIR}/tests/*.cpp
    )

    if(NOT TEST_SOURCES)
        message(FATAL_ERROR "BUILD_TEST is ON but no .cpp files found in tests/.")
    endif()

    # Rename executable from 'test' -> 'main'
    add_executable(main ${TEST_SOURCES})

    target_link_libraries(main
        PRIVATE
            ${PROJECT_NAME}
    )

    target_include_directories(main
        PRIVATE
            ${PROJECT_SOURCE_DIR}/include
            ${PROJECT_SOURCE_DIR}/tests
    )
endif()
