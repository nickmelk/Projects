#ifndef DIAGNOSTIC_RULE_HPP
#define DIAGNOSTIC_RULE_HPP

#include "logger.hpp"

template <typename T>
class DiagnosticRule
{
public:
    virtual ~DiagnosticRule() = default;
    virtual bool evaluate(T value) const = 0;
};

template <typename T>
class DiagnosticRuleBase : public DiagnosticRule<T>
{
public:
    explicit DiagnosticRuleBase(int id, std::string_view message,
        dengine::LogLevel level, Logger& logger);
    std::string_view message() const;
    dengine::LogLevel level() const;
    Logger& logger() const;

protected:
    int m_id {};
    std::string_view m_message {};
    dengine::LogLevel m_level {};
    Logger& m_logger;
};

template <typename T>
class LimitRule : public DiagnosticRuleBase<T>
{
public:
    explicit LimitRule(T limit, int id, std::string_view message,
        dengine::LogLevel level, Logger& logger);
    
    T limit() const;

protected:
    T m_limit {};
};

template <typename T>
class LowerLimitRule : public LimitRule<T>
{
public:
    using LimitRule<T>::LimitRule;

    bool evaluate(T value) const override;
};

template <typename T>
class UpperLimitRule : public LimitRule<T>
{
public:
    using LimitRule<T>::LimitRule;

    bool evaluate(T value) const override;
};

template <typename T>
class DeviationRule : public DiagnosticRuleBase<T>
{
public:
    explicit DeviationRule(T max_deviation, int id, std::string_view message,
        dengine::LogLevel level, Logger& logger);

    T max_deviation() const;
    bool evaluate(T value) const override;

private:
    T m_max_deviation {};
};

template <typename T>
class InRangeRule : public DiagnosticRuleBase<T>
{
public:
    explicit InRangeRule(T min, T max, int id, std::string_view message,
        dengine::LogLevel level, Logger& logger);

    T min() const;
    T max() const;
    bool evaluate(T value) const override;

private:
    T m_min {};
    T m_max {};
};

template <typename T>
class AnomaliesRule : public DiagnosticRuleBase<T>
{
public:
    explicit AnomaliesRule(T max_anomalies, int id, std::string_view message,
        dengine::LogLevel level, Logger& logger);

    T max_anomalies() const;
    bool evaluate(T value) const override;

private:
    T m_max_anomalies {};
};

template <typename T>
DiagnosticRuleBase<T>::DiagnosticRuleBase(int id, std::string_view message, dengine::LogLevel level,
    Logger& logger)
    : m_id {id}, m_message {message}, m_level {level}, m_logger {logger}
{

}

template <typename T>
std::string_view DiagnosticRuleBase<T>::message() const
{
    return m_message;
}

template <typename T>
dengine::LogLevel DiagnosticRuleBase<T>::level() const
{
    return m_level;
}

template <typename T>
Logger& DiagnosticRuleBase<T>::logger() const
{
    return m_logger;
}

template <typename T>
LimitRule<T>::LimitRule(T limit, int id, std::string_view message, dengine::LogLevel level,
        Logger& logger)
    : DiagnosticRuleBase<T> {id, message, level, logger}, m_limit {limit}
{

}

template <typename T>
T LimitRule<T>::limit() const
{
    return m_limit;
}

template <typename T>
bool LowerLimitRule<T>::evaluate(T value) const
{
    return value >= this->m_limit;
}

template <typename T>
bool UpperLimitRule<T>::evaluate(T value) const
{
    return value <= this->m_limit;
}

template <typename T>
DeviationRule<T>::DeviationRule(T max_deviation, int id,
    std::string_view message, dengine::LogLevel level, Logger& logger)
    : DiagnosticRuleBase<T> {id, message, level, logger},
      m_max_deviation {max_deviation}
{

}

template <typename T>
T DeviationRule<T>::max_deviation() const
{
    return m_max_deviation;
}

template <typename T>
bool DeviationRule<T>::evaluate(T value) const
{
    return value <= m_max_deviation;
}

template <typename T>
InRangeRule<T>::InRangeRule(T min, T max, int id, std::string_view message, dengine::LogLevel level,
        Logger& logger)
    : DiagnosticRuleBase<T> {id, message, level, logger}, m_min {min}, m_max {max}
{

}

template <typename T>
T InRangeRule<T>::min() const
{
    return min;
}

template <typename T>
T InRangeRule<T>::max() const
{
    return max;
}

template <typename T>
bool InRangeRule<T>::evaluate(T value) const
{
    return value >= m_min && value <= m_max;
}

template <typename T>
AnomaliesRule<T>::AnomaliesRule(T max_anomalies, int id,
    std::string_view message, dengine::LogLevel level, Logger& logger)
    : DiagnosticRuleBase<T> {id, message, level, logger},
      m_max_anomalies {max_anomalies}
{

}

template <typename T>
T AnomaliesRule<T>::max_anomalies() const
{
    return m_max_anomalies;
}

template <typename T>
bool AnomaliesRule<T>::evaluate(T value) const
{
    return value <= m_max_anomalies;
}

#endif
