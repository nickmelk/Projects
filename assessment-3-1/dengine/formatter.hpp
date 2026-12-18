#ifndef FORMATTER_HPP
#define FORMATTER_HPP

#include "sensor_reading.hpp"

#include <sstream>
#include <string_view>

class Formatter
{
public:
    template <typename T>
    static std::string format(const SensorReading<T>& reading);
    template <typename T>
    static std::string format(const SensorReading<T>& reading,
        std::string_view message);
    template <typename T>
    static std::string format(T value, std::string_view message);
};

template <typename T>
std::string Formatter::format(const SensorReading<T>& reading)
{
    std::ostringstream oss {};
    oss << reading.message << ": " << reading.value;
    return oss.str();
}

template <typename T>
std::string Formatter::format(const SensorReading<T>& reading,
    std::string_view message)
{
    std::ostringstream oss {};
    oss << message << ". ";
    oss << reading.message << ": " << reading.value;
    return oss.str();
}

template <typename T>
std::string Formatter::format(T value, std::string_view message)
{
    std::ostringstream oss {};
    oss << message << ". ";
    oss << ": " << value;
    return oss.str();
}

template <>
std::string Formatter::format<float>(const SensorReading<float>& reading);

#endif
