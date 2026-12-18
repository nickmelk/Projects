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

    constexpr int max_coolant_temperature {120};
    constexpr unsigned int max_engine_rpm {7000U};
    constexpr double min_battery_voltage {10.5};
    constexpr float min_oil_pressure {1.0F};

    constexpr std::string_view warning_coolant_temperature {
        "Engine overheat"
    };
    constexpr std::string_view warning_engine_rpm {
        "Engine overspeed"
    };
    constexpr std::string_view warning_battery_voltage {
        "Low battery voltage"
    };
    constexpr std::string_view warning_oil_pressure {
        "Low oil pressure"
    };

    constexpr const char* log_file {"message.log"};
    constexpr int log_levels {3};

    using LogLevelMessageMap = std::unordered_map<dengine::LogLevel,
        std::string_view>;

    inline const LogLevelMessageMap log_level_messages {
        {dengine::LogLevel::info, "INFO"},
        {dengine::LogLevel::warning, "WARNING"},
        {dengine::LogLevel::error, "ERROR"}
    };
}

#endif
