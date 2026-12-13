#include "internal/redis_server_impl.hpp"

#include "internal/logging.hpp"
#include "internal/redis_session.hpp"

namespace redis {

Server::Impl::Impl(ServerPort port)
    : tcp_server_{io_context_, port},
      command_handler_{database_} {}

void Server::Impl::run() {
  internal::logging::init();
  LOG_INFO("Server started on port {}", tcp_server_.getPort());

  asio::co_spawn(io_context_, acceptConnectionsInLoop(), asio::detached);
  io_context_.run();
}

void Server::Impl::stop() {
  // TODO: add graceful stop (close acceptor, active sessions, connections and
  //       io_context_)
  io_context_.stop();
}

asio::awaitable<void> Server::Impl::acceptConnectionsInLoop() {
  while (true) {
    auto connection = co_await tcp_server_.accept();
    asio::co_spawn(io_context_, handleConnection(std::move(connection)),
                   asio::detached);
  }
}

asio::awaitable<void> Server::Impl::handleConnection(
    internal::tcp::Connection connection) {
  auto session =
      internal::RedisSession{std::move(connection), command_handler_};

  try {
    co_await session.run();
  } catch (const std::exception& error) {
    // TODO: log error
  }

  co_return;
}

}  // namespace redis
