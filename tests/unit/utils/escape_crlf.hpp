#pragma once

#include <string>
#include <string_view>

namespace redis::internal::tests {

std::string escapeCrLf(std::string_view value);

}  // namespace redis::internal::tests
