#ifndef RULE_GENERATOR_HPP
#define RULE_GENERATOR_HPP

#include "dengine_constants.hpp"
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
    template <typename T, typename U>
    std::unique_ptr<DiagnosticRuleBase<T>> make_deviation(U max_deviation,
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

template <typename T, typename U>
std::unique_ptr<DiagnosticRuleBase<T>> RuleGenerator::make_deviation(U max_deviation,
    std::string_view message, dengine::LogLevel level, Logger<T>& logger)
{
    return std::make_unique<DeviationRule<T, U>>(max_deviation, m_id_counter++,
        message, level, logger);
}

#endif
