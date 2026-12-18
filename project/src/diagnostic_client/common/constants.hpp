#ifndef CONSTANTS_HPP
#define CONSTANTS_HPP

#include <array>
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

    constexpr int temperature_reading_types {3};
    constexpr int voltage_reading_types {2};

    constexpr float max_rpm_deviation {100.0F};

    constexpr std::array<int, temperature_reading_types> temperature_mins {
        0, 0, -40
    };
    constexpr std::array<int, temperature_reading_types> temperature_maxs {
        130, 90, 120
    };
    constexpr std::array<float, voltage_reading_types> voltage_mins {
        10.5F, 4.8F
    };
    constexpr std::array<float, voltage_reading_types> voltage_maxs {
        14.8F, 5.2F
    };

    constexpr int max_battery_voltage_anomalies {3};
    constexpr int max_coolant_temperature_anomalies {5};

    constexpr std::array<std::string_view, temperature_reading_types> temperature_warnings {
        "Engine temperature is out of range",
        "Gearbox temparature is out of range",
        "Coolant temparature is out of range"
    };
    constexpr std::array<std::string_view, voltage_reading_types> voltage_warnings {
        "Battery voltage is out of range",
        "CAN voltage is out of range"
    };

    constexpr std::string_view error_normalization {
        "Normalization failure"
    };
    constexpr std::string_view error_battery_failure {
        "Battery failure"
    };
    constexpr std::string_view error_engine_failure {
        "Engine failure"
    };
    constexpr std::string_view error_unknown_reading {
        "Unknown reading"
    };
}

#endif
