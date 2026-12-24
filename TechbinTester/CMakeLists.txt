cmake_minimum_required(VERSION 3.16)

option(USE_LOCAL_SHARED_LIBRARIES "Use local prebuilt shared libraries." OFF)

set(APP_OUTPUT_DIR "${CMAKE_BINARY_DIR}/bin")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")

project(TechbinTester LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Core)

qt_standard_project_setup()

qt_add_executable(TechbinTester
  main.cpp
)

target_link_libraries(TechbinTester PRIVATE Techbin)

install(TARGETS TechbinTester
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

configure_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/misc/data.bin"
    "${CMAKE_CURRENT_BINARY_DIR}/misc/data.bin"
    COPYONLY
)

# NOTE: Using library from github : https://stackoverflow.com/questions/74577979/how-to-idiomatically-add-external-library-dependencies-that-use-git-and-cmake-to
