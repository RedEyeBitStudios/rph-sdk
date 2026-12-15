cmake_minimum_required(VERSION 3.30)

set(ROOT_DIR ${CMAKE_SOURCE_DIR}/root)

include("${ROOT_DIR}/cmake/info.cmake")
project(rph LANGUAGES CXX VERSION ${RPH_SDK_VERSION_MAJOR}.${RPH_SDK_VERSION_MINOR}.${RPH_SDK_VERSION_HOTFIX})
include("${ROOT_DIR}/cmake/cpp.cmake")

option(BUILD_TESTS ON)

message(STATUS "BUILD_TESTS: ${BUILD_TESTS}")

include_directories(${ROOT_DIR}/include)

add_library(${CMAKE_PROJECT_NAME} STATIC)
target_sources(${CMAKE_PROJECT_NAME} PRIVATE

)

if (${BUILD_TESTS})
    #include(CTest)
    #enable_testing()
    #add_subdirectory(${CMAKE_SOURCE_DIR}/tests-source)
endif()