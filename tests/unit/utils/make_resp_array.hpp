#pragma once

#include <vector>

#include "internal/resp/values.hpp"

namespace redis::internal::tests {

resp::Value makeRespArray(std::vector<resp::Value> values);

}  // namespace redis::internal::tests
