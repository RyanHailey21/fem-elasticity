#ifndef FEM_COMMON_UTILITIES_H
#define FEM_COMMON_UTILITIES_H

#include <string>

namespace fem {
namespace utils {

void log(const std::string& message);
void ensure(bool condition, const std::string& message);

} // namespace utils
} // namespace fem

#endif // FEM_COMMON_UTILITIES_H
