find_package(GTest CONFIG REQUIRED)

add_executable(redis-unittests
    resp_parser_tests.cpp
)
target_include_directories(redis-unittests
    PRIVATE
        ${PROJECT_SOURCE_DIR}/src
)
target_link_libraries(redis-unittests
    PRIVATE
        GTest::gtest_main
        redis-lib
)

include(GoogleTest)
gtest_discover_tests(redis-unittests)
