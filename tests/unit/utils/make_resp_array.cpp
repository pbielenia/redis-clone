#include "utils/make_resp_array.hpp"

namespace redis::internal::tests {

resp::Value makeRespArray(std::vector<resp::Value> values) {
  return {resp::Array{values}};
}

}  // namespace redis::internal::tests
