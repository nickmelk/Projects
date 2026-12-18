#include "formatter.hpp"
#include "sensor_reading.hpp"

#include <iomanip>
#include <sstream>
#include <string_view>

template <>
std::string Formatter::format<float>(const SensorReading<float>& reading)
{
    std::ostringstream oss {};
    oss << reading.message << ". " << std::fixed << std::setprecision(2)
        << reading.value;
    return oss.str();
}
