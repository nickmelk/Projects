#ifndef RULE_GENERATOR_HPP
#define RULE_GENERATOR_HPP

#include "constants.hpp"
#include "diagnostic_rule.hpp"
#include "logger.hpp"

#include <memory>
#include <string_view>

class RuleGenerator
{
public:
    template <typename T>
    std::unique_ptr<DiagnosticRuleBase<T>> make_lower_limit(T limit,
        std::string_view message, dengine::LogLevel level, Logger<T>& logger);
    template <typename T>
    std::unique_ptr<DiagnosticRuleBase<T>> make_upper_limit(T limit,
        std::string_view message, dengine::LogLevel level, Logger<T>& logger);
    template <typename T>
    std::unique_ptr<DiagnosticRuleBase<T>> make_in_range(T min, T max,
        std::string_view message, dengine::LogLevel level, Logger<T>& logger);
    template <typename T>
    std::unique_ptr<DiagnosticRuleBase<T>> make_deviation(T max_deviation,
        std::string_view message, dengine::LogLevel level, Logger<T>& logger);
    template <typename T>
    std::unique_ptr<DiagnosticRuleBase<T>> make_anomalies(T max_anomalies,
        std::string_view message, dengine::LogLevel level, Logger<T>& logger);

private:
    int m_id_counter {0};
};

template <typename T>
std::unique_ptr<DiagnosticRuleBase<T>> RuleGenerator::make_lower_limit(
    T limit, std::string_view message, dengine::LogLevel level, Logger<T>& logger)
{
    return std::make_unique<LowerLimitRule<T>>(limit, m_id_counter++, message,
        level, logger);
}

template <typename T>
std::unique_ptr<DiagnosticRuleBase<T>> RuleGenerator::make_upper_limit(T limit,
    std::string_view message, dengine::LogLevel level, Logger<T>& logger)
{
    return std::make_unique<UpperLimitRule<T>>(limit, m_id_counter++, message,
        level, logger);
}

template <typename T>
std::unique_ptr<DiagnosticRuleBase<T>> RuleGenerator::make_in_range(T min,
    T max, std::string_view message, dengine::LogLevel level, Logger<T>& logger)
{
    return std::make_unique<InRangeRule<T>>(min, max, m_id_counter++, message,
        level, logger);
}

template <typename T>
std::unique_ptr<DiagnosticRuleBase<T>> RuleGenerator::make_deviation(T max_deviation,
    std::string_view message, dengine::LogLevel level, Logger<T>& logger)
{
    return std::make_unique<DeviationRule<T>>(max_deviation, m_id_counter++,
        message, level, logger);
}

template <typename T>
std::unique_ptr<DiagnosticRuleBase<T>> RuleGenerator::make_anomalies(T max_anomalies,
    std::string_view message, dengine::LogLevel level, Logger<T>& logger)
{
    return std::make_unique<AnomaliesRule<T>>(max_anomalies, m_id_counter++,
        message, level, logger);
}

#endif
