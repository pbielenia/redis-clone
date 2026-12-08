find_package(GTest CONFIG REQUIRED)

add_executable(resis-unittests
    "tests/resp_array_parser_unittests.cpp"
)
target_link_libraries(resis-unittests
    PRIVATE
        redis-lib
        GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(resis-unittests})
