add_executable(test_400ms_AF test_400ms_AF.cpp ${DIRAMO_SOURCES})

target_include_directories(
    test_400ms_AF
    PRIVATE
    ${PROJECT_SOURCE_DIR}/inc
    ${PROJECT_SOURCE_DIR}/src
)

target_link_libraries(test_400ms_AF PRIVATE Boost::json)
target_compile_options(test_400ms_AF PRIVATE ${DIRAMO_WARNING_FLAGS} -fsanitize=undefined)
target_link_options(test_400ms_AF PRIVATE -fsanitize=undefined)
target_compile_definitions(test_400ms_AF PRIVATE DIRAMO_CONFIG_FILE="${PROJECT_SOURCE_DIR}/src/config/config.json")

add_custom_command(
    TARGET test_400ms_AF POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
    "${CMAKE_CURRENT_SOURCE_DIR}/test.jpg"
    $<TARGET_FILE_DIR:test_400ms_AF>/test.jpg
)

add_test(NAME test_400ms_AF COMMAND test_400ms_AF)
set_tests_properties(test_400ms_AF PROPERTIES WORKING_DIRECTORY $<TARGET_FILE_DIR:test_400ms_AF>)

