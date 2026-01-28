#include "fem/common/Utilities.h"

#include <iostream>
#include <stdexcept>

namespace fem {
namespace utils {

void log(const std::string& message) {
  std::cout << message << "\n";
}

void ensure(bool condition, const std::string& message) {
  if (!condition) {
    throw std::runtime_error(message);
  }
}

} // namespace utils
} // namespace fem
