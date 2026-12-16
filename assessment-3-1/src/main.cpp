#include "assessment-3-1/dengine/constants.hpp"
#include "assessment-3-1/dengine/diagnostic_engine.hpp"
#include "assessment-3-1/dengine/logger.hpp"
#include "assessment-3-1/dengine/rule_generator.hpp"

#include <memory>

int main()
{
    DiagnosticEngine engine {};
    RuleGenerator generator {};

    constexpr int coolant_temperature_reading {100};
    constexpr unsigned int engine_rpm_reading {7500U};
    constexpr double battery_voltage_reading {10.5};
    constexpr float oil_pressure_reading {0.5F};

    auto ct_rule {generator.make_upper_limit(
        dengine::max_coolant_temperature, dengine::warning_coolant_temperature,
        *std::make_unique<FileLogger<int>>(dengine::LogLevel::warning, dengine::log_file)
    )};
    auto erpm_rule {generator.make_upper_limit(
        dengine::max_engine_rpm, dengine::warning_engine_rpm,
        dlog::unsigned_int_logger
    )};
    auto bv_rule {generator.make_lower_limit(
        dengine::min_battery_voltage, dengine::warning_battery_voltage,
        dlog::float_logger
    )};
    auto op_rule {generator.make_lower_limit(
        dengine::min_oil_pressure, dengine::warning_oil_pressure,
        *std::make_unique<FileLogger<float>>(dengine::LogLevel::warning, dengine::log_file)
    )};

    engine.evaluate(coolant_temperature_reading, *ct_rule);
    engine.evaluate(engine_rpm_reading, *erpm_rule);
    engine.evaluate(battery_voltage_reading, *bv_rule);
    engine.evaluate(oil_pressure_reading, *op_rule);

    return 0;
}
