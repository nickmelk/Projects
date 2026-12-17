#include "formatter.hpp"

#include <iomanip>
#include <sstream>
#include <string_view>

template <>
std::string Formatter::format<float>(float value, std::string_view message)
{
    std::ostringstream oss {};
    oss << message << " (" << std::fixed << std::setprecision(2) << value << ")";
    return oss.str();
}
