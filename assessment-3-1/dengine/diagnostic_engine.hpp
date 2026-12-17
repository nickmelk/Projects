#ifndef DIAGNOSTIC_ENGINE_HPP
#define DIAGNOSTIC_ENGINE_HPP

#include "constants.hpp"
#include "diagnostic_rule.hpp"
#include "formatter.hpp"

#include <array>

class DiagnosticEngine
{
public:
    template <typename T>
    bool evaluate(T reading, const DiagnosticRuleBase<T>& rule);
};

template <typename T>
bool DiagnosticEngine::evaluate(T reading, const DiagnosticRuleBase<T>& rule)
{
    if (!rule.evaluate(reading))
    {
        rule.logger().log(Formatter::format(reading, rule.message()),
            rule.level());
        return false;
    }
    else
    {
        rule.logger().log(Formatter::format(reading, rule.message()),
            dengine::LogLevel::info);
        return true;
    }
}

#endif
