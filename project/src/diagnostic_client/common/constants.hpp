#ifndef CONSTANTS_HPP
#define CONSTANTS_HPP

#include <string_view>

namespace constants
{
    enum class ReadingType
    {
        engine_temperature,
        gearbox_temperature,
        coolant_temperature,
        engine_rpm,
        battery_voltage,
        can_voltage,
        speed_reading,
    };

    constexpr std::string_view ip_address {"127.0.0.1"};
    constexpr int port {5005};
}

#endif
