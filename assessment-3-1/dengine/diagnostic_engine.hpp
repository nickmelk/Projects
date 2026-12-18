#ifndef DIAGNOSTIC_ENGINE_HPP
#define DIAGNOSTIC_ENGINE_HPP

#include "constants.hpp"
#include "diagnostic_rule.hpp"
#include "formatter.hpp"
#include "sensor_reading.hpp"

class DiagnosticEngine
{
public:
    template <typename T>
    bool evaluate(const SensorReading<T>& reading,
        const DiagnosticRuleBase<T>& rule);
    template <typename T>
    bool evaluate(T value, const DiagnosticRuleBase<T>& rule);
};

template <typename T>
bool DiagnosticEngine::evaluate(const SensorReading<T>& reading,
    const DiagnosticRuleBase<T>& rule)
{
    if (!rule.evaluate(reading.value))
    {
        rule.logger().log(Formatter::format(reading, rule.message()),
            rule.level());
        return false;
    }
    else
    {
        rule.logger().log(Formatter::format(reading), dengine::LogLevel::info);
        return true;
    }
}

template <typename T>
bool DiagnosticEngine::evaluate(T value, const DiagnosticRuleBase<T>& rule)
{
    if (!rule.evaluate(value))
    {
        rule.logger().log(Formatter::format(value, rule.message()),
            rule.level());
        return false;
    }
    return true;
}

#endif
