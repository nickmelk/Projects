#ifndef FORMATTER_HPP
#define FORMATTER_HPP

#include <sstream>
#include <string_view>

class Formatter
{
public:
    template <typename T>
    static std::string format(T value, std::string_view message);
};

template <typename T>
std::string Formatter::format(T value, std::string_view message)
{
    std::ostringstream oss {};
    oss << message << " (" << value << ")";
    return oss.str();
}

template <>
std::string Formatter::format<float>(float value, std::string_view message);

#endif
