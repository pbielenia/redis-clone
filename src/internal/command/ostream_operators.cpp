#include "internal/command/ostream_operators.hpp"

#include <utility>

#include "internal/ostream_utils.hpp"

namespace redis::internal::command {

std::ostream& operator<<(std::ostream& os, Error error) {
  switch (error) {
    case Error::InvalidRootType:
      os << "InvalidRootType";
      break;
    case Error::EmptyInput:
      os << "EmptyInput";
      break;
    case Error::InvalidCommandRespType:
      os << "InvalidCommandRespType";
      break;
    case Error::NotSupportedCommand:
      os << "NotSupportedCommand";
      break;
    case Error::InvalidArguments:
      os << "InvalidArguments";
      break;
    default:
      std::unreachable();
  }
  return os;
}

std::ostream& operator<<(std::ostream& os, const PingCommand& command) {
  using redis::internal::operator<<;
  return os << "PingCommand{ message: " << command.message << " }";
}

std::ostream& operator<<(std::ostream& os, const EchoCommand& command) {
  return os << "EchoCommand{ message: " << command.message << " }";
}

std::ostream& operator<<(std::ostream& os, const GetCommand& command) {
  return os << "GetCommand{ key: " << command.key << " }";
}

std::ostream& operator<<(std::ostream& os, const Expiration::Unit& unit) {
  switch (unit) {
    case Expiration::Unit::Seconds:
      os << "Seconds";
      break;
    case Expiration::Unit::Milliseconds:
      os << "Milliseconds";
      break;
    default:
      std::unreachable();
  }
  return os;
}

std::ostream& operator<<(std::ostream& os, const Expiration& expiration) {
  return os << "{ " << expiration.value << " " << expiration.unit << " }";
}

std::ostream& operator<<(std::ostream& os, const SetCommand& command) {
  using redis::internal::operator<<;
  return os << "SetCommand{ key: " << command.key
            << ", value: " << command.value
            << ", expiration: " << command.expiration << " }";
}

std::ostream& operator<<(std::ostream& os, const Command& command) {
  std::visit([&os](const auto& item) { os << item; }, command);
  return os;
}

}  // namespace redis::internal::command
