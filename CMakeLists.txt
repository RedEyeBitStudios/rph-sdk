cmake_minimum_required(VERSION 3.30)

set(ROOT_DIR ${CMAKE_SOURCE_DIR}/root)

include("$ENV{RPH_SDK_PATH}/cmake/info.cmake")
project(rph-sdk LANGUAGES CXX VERSION 0.0.2)
include("$ENV{RPH_SDK_PATH}/cmake/cpp.cmake")


option(BUILD_TESTS ON)

message(STATUS "BUILD_TESTS: ${BUILD_TESTS}")

include_directories(${ROOT_DIR}/include)

set(TARGET_SOURCE_LIST
        errlib
        file_descriptor
        locale
)
set(TARGET_UTILITY rdn-utility)
add_library(${TARGET_UTILITY} STATIC ${CMAKE_SOURCE_DIR}/source/placeholder.cpp)
foreach (ITERATOR ${TARGET_SOURCE_LIST})
    add_subdirectory(${CMAKE_SOURCE_DIR}/source/${ITERATOR})
endforeach()

if (${BUILD_TESTS})
    include(CTest)
    enable_testing()
    add_subdirectory(${CMAKE_SOURCE_DIR}/tests-source)
endif()