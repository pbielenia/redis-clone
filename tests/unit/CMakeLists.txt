find_package(GTest CONFIG REQUIRED)

add_executable(redis-unittests
    utils/escape_crlf.cpp
    utils/make_resp_array.cpp
    command_handler_unittests.cpp
    command_parse_unittests.cpp
    database_unittests.cpp
    input_handler_unittests.cpp
    resp_cursor_unittests.cpp
    resp_parse_tests.cpp
    resp_serialize_unittests.cpp
)
target_include_directories(redis-unittests
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${PROJECT_SOURCE_DIR}/src
)
target_link_libraries(redis-unittests
    PRIVATE
        GTest::gmock
        GTest::gtest_main
        redis-lib
)

include(GoogleTest)
gtest_discover_tests(redis-unittests)
