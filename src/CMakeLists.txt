find_package(asio CONFIG REQUIRED)
find_package(spdlog CONFIG REQUIRED)

add_library(redis-lib
    "internal/command/handler.cpp"
    "internal/command/ostream_operators.cpp"
    "internal/command/parse.cpp"

    "internal/resp/cursor.cpp"
    "internal/resp/ostream_operators.cpp"
    "internal/resp/parse.cpp"
    "internal/resp/serialize.cpp"

    "internal/tcp/connection_impl.cpp"
    "internal/tcp/server.cpp"

    "internal/database.cpp"
    "internal/input_handler.cpp"
    "internal/redis_server_impl.cpp"
    "internal/redis_session.cpp"

    "server.cpp"
)

target_include_directories(redis-lib
    PUBLIC
        ${PROJECT_SOURCE_DIR}/include
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
)

target_compile_features(redis-lib
    PUBLIC
        cxx_std_23
)

target_compile_definitions(redis-lib
    PRIVATE
        ASIO_NO_DEPRECATED
)

target_compile_options(redis-lib
    PRIVATE
        -Wall
        -Wextra
        -Wswitch
)

target_link_libraries(redis-lib
    PRIVATE
        asio::asio
        spdlog::spdlog
)
