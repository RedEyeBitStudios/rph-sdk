cmake_minimum_required(VERSION 3.30)

set(ROOT_DIR ${CMAKE_SOURCE_DIR}/root)

include("${ROOT_DIR}/cmake/info.cmake")
set(CMAKE_POSITION_INDEPENDENT_CODE ON)
project(rph LANGUAGES CXX VERSION ${RPH_SDK_VERSION_MAJOR}.${RPH_SDK_VERSION_MINOR}.${RPH_SDK_VERSION_HOTFIX})
include("${ROOT_DIR}/cmake/cpp.cmake")

option(BUILD_TESTS "Enables building unit tests." ON)
option(BUILD_EXPERIMENTALS "Enables building features that are not currently merged into stable branch." ON)

message(STATUS "BUILD_TESTS: ${BUILD_TESTS}")
message(STATUS "BUILD_EXPERIMENTALS: ${BUILD_EXPERIMENTALS}")

include_directories(${ROOT_DIR}/include)

add_library(${CMAKE_PROJECT_NAME} STATIC)
target_sources(${CMAKE_PROJECT_NAME} PRIVATE
        source/fundamentals.cpp
        source/system_locale-gnulinux.cpp

        source/exceptions/missing_file.cpp
)
target_link_libraries(${CMAKE_PROJECT_NAME} PRIVATE
        stdc++exp
)

if (${BUILD_EXPERIMENTALS})
    add_subdirectory("source/experimentals")
endif()

file(WRITE "${CMAKE_BINARY_DIR}/metadata" "${RPH_SDK_VERSION_MAJOR}.${RPH_SDK_VERSION_MINOR}.${RPH_SDK_VERSION_HOTFIX}-x86_64-gnulinux")

if (${BUILD_TESTS})
    include(CTest)
    enable_testing()
    add_subdirectory(${CMAKE_SOURCE_DIR}/source-tests)
endif()