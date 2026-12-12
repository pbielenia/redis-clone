#pragma once

#include <ostream>

#include "internal/command/commands.hpp"
#include "internal/command/parse.hpp"

namespace redis::internal::command {

std::ostream& operator<<(std::ostream& os, Error error);

std::ostream& operator<<(std::ostream& os, const PingCommand& command);
std::ostream& operator<<(std::ostream& os, const EchoCommand& command);
std::ostream& operator<<(std::ostream& os, const GetCommand& command);
std::ostream& operator<<(std::ostream& os, const Expiration& expiration);
std::ostream& operator<<(std::ostream& os, const Expiration::Unit& unit);
std::ostream& operator<<(std::ostream& os, const SetCommand& command);
std::ostream& operator<<(std::ostream& os, const Command& command);

}  // namespace redis::internal::command
