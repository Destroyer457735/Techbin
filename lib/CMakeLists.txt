cmake_minimum_required(VERSION 3.16)

project(Techbin LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(Techbin SHARED
    src/techbin.h src/techbinConstants.h src/techbinConverters.h src/techbinGenericTypes.h
    src/techbinHelpers.h src/techbinIncludes.h

    src/techbin.cpp src/techbinConverters.cpp src/techbinHelpers.cpp
)

set_target_properties(Techbin PROPERTIES
    LIBRARY_OUTPUT_DIRECTORY "${APP_OUTPUT_DIR}"
    RUNTIME_OUTPUT_DIRECTORY "${APP_OUTPUT_DIR}"
)

target_include_directories(Techbin PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src/
)
