#ifndef DENGINE_CONSTANTS_HPP
#define DENGINE_CONSTANTS_HPP

#include <string_view>
#include <unordered_map>

namespace dengine
{
    enum class LogLevel
    {
        info,
        warning,
        error,
    };

    constexpr int coolant_temperature_limit {120};
    constexpr unsigned int engine_rpm_limit {7000U};
    constexpr double battery_voltage_limit {10.5};
    constexpr float oil_pressure_limit {1.0F};

    constexpr std::string_view msg_engine_overheat {"Engine overheat"};
    constexpr std::string_view msg_engine_overspeed {"Engine overspeed"};
    constexpr std::string_view msg_low_battery_voltage {"Low battery voltage"};
    constexpr std::string_view msg_low_oil_pressure {"Low oil pressure"};

    constexpr const char* log_file {"message.log"};
    constexpr int log_levels {3};

    using LogLevelMessageMap = std::unordered_map<dengine::LogLevel,
        std::string_view>;

    const LogLevelMessageMap log_level_messages {
        {dengine::LogLevel::info, "INFO"},
        {dengine::LogLevel::warning, "WARNING"},
        {dengine::LogLevel::error, "ERROR"}
    };
}

#endif
