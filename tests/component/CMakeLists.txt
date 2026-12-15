find_package(GTest CONFIG REQUIRED)
find_package(asio CONFIG REQUIRED)

add_executable(redis-component_tests
    redis_session_tests.cpp
)
target_include_directories(redis-component_tests
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${PROJECT_SOURCE_DIR}/src
)
target_compile_definitions(redis-component_tests
    PRIVATE
        ASIO_NO_DEPRECATED
)
target_link_libraries(redis-component_tests
    PRIVATE
        GTest::gmock
        GTest::gtest_main
        asio::asio
        redis-lib
)

include(GoogleTest)
gtest_discover_tests(redis-component_tests)
