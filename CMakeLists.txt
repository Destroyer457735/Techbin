cmake_minimum_required(VERSION 3.16)

project(Techbin LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(Techbin SHARED
    techbin.h techbinConverters.h techbinConverters.cpp
)

target_include_directories(Techbin PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)