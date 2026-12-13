#include <iomanip>
#include <iostream>
#include <optional>
#include <string_view>

#include "redis/server.hpp"

std::optional<std::uint16_t> parsePort(std::string_view arg) {
  unsigned int port;

  auto [ptr, error_code] =
      std::from_chars(arg.data(), arg.data() + arg.size(), port);

  if (error_code != std::errc{} || ptr != arg.data() + arg.size()) {
    return std::nullopt;
  }

  if (port == 0 || port > UINT16_MAX) {
    return std::nullopt;
  }

  return static_cast<uint16_t>(port);
}

int main(int argc, char* argv[]) {
  if (argc != 3 || std::string_view(argv[1]) != "--port") {
    std::cerr << "Usage: redis-server --port <port>\n";
    return 1;
  }

  const auto port = parsePort(argv[2]);
  if (!port.has_value()) {
    std::cerr << "Could not parse port argument: " << std::quoted(argv[2])
              << "\n";
    return 2;
  }

  redis::Server server{port.value()};
  server.run();
}
