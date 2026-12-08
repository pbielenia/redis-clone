cmake_minimum_required(VERSION 3.13)

project(redis-starter LANGUAGES CXX)

set(CMAKE_CXX_EXTENSIONS OFF)

option(BUILD_TESTS "Build tests" OFF)

add_subdirectory(src)

add_executable(redis-server
    "apps/server/main.cpp"
)
target_link_libraries(redis-server
    PRIVATE
        redis-lib
)

if (BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests/unit)
endif()
