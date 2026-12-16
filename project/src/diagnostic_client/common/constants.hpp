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

    inline constexpr std::string_view ip_address {"127.0.0.1"};
    inline constexpr int port {5005};

    inline constexpr float max_rpm_deviation {100.0F};

    inline constexpr float min_battery_voltage {10.5F};
    inline constexpr float max_battery_voltage {14.8F};
    inline constexpr float min_can_voltage {4.8F};
    inline constexpr float max_can_voltage {5.2F};

    inline constexpr int min_engine_temperature {0};
    inline constexpr int max_engine_temperature {130};
    inline constexpr int min_gearbox_temperature {0};
    inline constexpr int max_gearbox_temperature {90};
    inline constexpr int min_coolant_temperature {-40};
    inline constexpr int max_coolant_temperature {120};

    inline constexpr int max_battery_voltage_failures {3};
    inline constexpr int max_coolant_temperature_failures {5};
}

#endif
