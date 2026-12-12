#pragma once

#include "internal/resp/values.hpp"

namespace redis::internal::resp {

std::string serialize(const Value& value);

}  // namespace redis::internal::resp
