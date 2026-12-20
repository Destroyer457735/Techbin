cmake_minimum_required(VERSION 3.16)

project(Techbin LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(Techbin STATIC
    techbin.h techbinConverters.h techbinConverters.cpp
)