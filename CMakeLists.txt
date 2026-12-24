cmake_minimum_required(VERSION 3.16)

set(APP_OUTPUT_DIR "${CMAKE_BINARY_DIR}/bin")
option(BUILD_TEST_PROGRAM "Build a test executable for development." OFF)

add_subdirectory(lib)
if(BUILD_TEST_PROGRAM)
    add_subdirectory(TechbinTester)
endif()
