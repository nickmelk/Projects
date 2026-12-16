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

    inline constexpr int max_coolant_temperature {120};
    inline constexpr unsigned int max_engine_rpm {7000U};
    inline constexpr double min_battery_voltage {10.5};
    inline constexpr float min_oil_pressure {1.0F};

    inline constexpr std::string_view warning_coolant_temperature {
        "Engine overheat"
    };
    inline constexpr std::string_view warning_engine_rpm {
        "Engine overspeed"
    };
    inline constexpr std::string_view warning_battery_voltage {
        "Low battery voltage"
    };
    inline constexpr std::string_view warning_oil_pressure {
        "Low oil pressure"
    };

    inline constexpr const char* log_file {"message.log"};
    inline constexpr int log_levels {3};

    using LogLevelMessageMap = std::unordered_map<dengine::LogLevel,
        std::string_view>;

    inline const LogLevelMessageMap log_level_messages {
        {dengine::LogLevel::info, "INFO"},
        {dengine::LogLevel::warning, "WARNING"},
        {dengine::LogLevel::error, "ERROR"}
    };
}

#endif
