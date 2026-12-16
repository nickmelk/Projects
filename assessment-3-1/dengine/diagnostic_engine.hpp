#ifndef DIAGNOSTIC_ENGINE_HPP
#define DIAGNOSTIC_ENGINE_HPP

#include "diagnostic_rule.hpp"

class DiagnosticEngine
{
public:
    template <typename T>
    void evaluate(T reading, const DiagnosticRuleBase<T>& rule);
};

template <typename T>
void DiagnosticEngine::evaluate(T reading, const DiagnosticRuleBase<T>& rule)
{
    rule.logger().log(reading, rule.message(), rule.level());
}

#endif
