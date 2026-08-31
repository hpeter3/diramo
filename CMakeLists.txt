cmake_minimum_required(VERSION 3.20)

project(diramo VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(TEST "Build tests" ON)

#find_package(Boost REQUIRED COMPONENTS json)
find_package(boost_json CONFIG REQUIRED)
set( DIRAMO_WARNING_FLAGS
    -Wall
    -Wextra
    -Wpedantic
    -Wconversion
    -Wsign-conversion
    -Wshadow
    -Wcast-align
    -Wcast-qual
    -Wold-style-cast
    -Wformat=2
    -Wundef
    -Wnull-dereference
    -Wdouble-promotion
    -Wimplicit-fallthrough
    -Wmissing-declarations
    -Wredundant-decls
    -Wlogical-op
    -Wduplicated-cond
    -Wduplicated-branches
    -Wuseless-cast
    -Woverloaded-virtual
    -Wnon-virtual-dtor
    -Wzero-as-null-pointer-constant
    -Wextra-semi
)

set(DIRAMO_SOURCES
    ${PROJECT_SOURCE_DIR}/src/DCPLayer.cpp
    ${PROJECT_SOURCE_DIR}/src/util/BitIO.cpp
    ${PROJECT_SOURCE_DIR}/src/util/CRC16.cpp
    ${PROJECT_SOURCE_DIR}/src/util/CRC8.cpp
    ${PROJECT_SOURCE_DIR}/src/config/Configurator.cpp
    ${PROJECT_SOURCE_DIR}/src/FACImplementation.cpp
    ${PROJECT_SOURCE_DIR}/src/SDCImplementation.cpp
    ${PROJECT_SOURCE_DIR}/src/SlideShowEncoder.cpp
    ${PROJECT_SOURCE_DIR}/src/MSCDataGroupEncoder.cpp
    ${PROJECT_SOURCE_DIR}/src/MSCPacketEncoder.cpp
)

if(TEST)
    enable_testing()
    add_subdirectory(src/tests/simple_tests)
endif()