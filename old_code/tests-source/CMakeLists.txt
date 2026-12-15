set(RT_DIR ${CMAKE_BINARY_DIR}/runtime-tests)
set(TEST_FILE_NAME "test.bin")

add_custom_target(prepare.tests COMMAND )

file(MAKE_DIRECTORY ${RT_DIR})
file(REMOVE ${RT_DIR}/${TEST_FILE_NAME})

function(GenerateUnitTest TEST_NAME)
    message(STATUS "${TEST_NAME}")
    add_executable(${TEST_NAME})
    target_sources(${TEST_NAME} PRIVATE
            ${TEST_NAME}.cpp
    )
    target_link_libraries(${TEST_NAME} PRIVATE
            ${TARGET_UTILITY}
    )
    add_dependencies(${TEST_NAME} ${TARGET_UTILITY})
    add_test(NAME ${TEST_NAME} COMMAND ${TEST_NAME})
    set_property(TEST ${TEST_NAME} PROPERTY ENVIRONMENT RPH_SDK_PATH=$ENV{RPH_SDK_PATH})
    set_property(TEST ${TEST_NAME} PROPERTY WORKING_DIRECTORY ${RT_DIR})
endfunction()

GenerateUnitTest(errlib.locale)
GenerateUnitTest(fd.create)
GenerateUnitTest(fd.write)
GenerateUnitTest(fd.read)

add_compile_definitions(
        TEST_FILE_NAME="${TEST_FILE_NAME}"
)
set_tests_properties(fd.create PROPERTIES FIXTURES_SETUP fd.write-setup)
set_tests_properties(fd.write PROPERTIES
        FIXTURES_REQUIRED fd.write-setup
        FIXTURES_SETUP fd.read-setup
)
set_tests_properties(fd.read PROPERTIES
        FIXTURES_REQUIRED fd.read-setup
)