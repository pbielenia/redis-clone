#include "redis_session.hpp"

#include <span>

#include "internal/resp/parser.hpp"

namespace redis::internal {
RedisSession::RedisSession(tcp::Connection connection,
                           command::Handler& command_handler)
    : connection_{std::move(connection)},
      command_handler_{command_handler} {}

asio::awaitable<void> RedisSession::run() {
  while (true) {
    //   // TODO: move outside the loop? refine buffer size
    std::array<std::byte, 4096> buffer;
    const auto bytes_read = co_await connection_.read(buffer);

    if (bytes_read == 0) {
      // TODO: add debug log
      break;
    }

    //   // TODO: add debug log
    //   std::cout << "Message: \"" << std::string{buffer.begin(), buffer.end()}
    //             << "\"\n";

    //   // TODO:
    //   // - auto command = parser_.parse(bytes_read);
    //   // - auto result = executeCommand(command);
    //   // - auto response = protocol_.serialize(result);

    // TODO: add data buffering to work with incomplete parses
    const auto response = std::string_view{"+PONG\r\n"};
    co_await connection_.write(std::as_bytes(std::span{response}));
  }

  connection_.close();
}

asio::awaitable<void> RedisSession::processInput() {
  // TODO
  co_return;
}

asio::awaitable<bool> RedisSession::readData() {
  // TODO
  co_return false;
}

asio::awaitable<void> RedisSession::processCommands() {
  // TODO
  co_return;
}

}  // namespace redis::internal
