#ifndef MESSAGE_PROCESSOR_HPP
#define MESSAGE_PROCESSOR_HPP

#include "../../common/constants.hpp"
#include "../../protobuf/schema.pb.h"
#include "../shared_message_queue/shared_message_queue.hpp"
#include "../thread_handler/thread_handler.hpp"

#include "assessment-3-1/dengine/diagnostic_engine.hpp"
#include "assessment-3-1/dengine/rule_generator.hpp"

#include <array>
#include <atomic>
#include <memory>
#include <string_view>

class MessageProcessor
{
public:
    constexpr static std::string_view unknown_reading {"Unknown reading"};

    void start(SharedMessageQueue& queue, const std::atomic_bool& is_running);

private:
    using IntRulePtr = std::unique_ptr<DiagnosticRuleBase<int>>;
    using FloatRulePtr = std::unique_ptr<DiagnosticRuleBase<float>>;

    using TemperatureRules =
        std::array<IntRulePtr, constants::temperature_reading_types>;
    using VoltageRules =
        std::array<FloatRulePtr, constants::voltage_reading_types>;

    void loop(SharedMessageQueue& queue, const std::atomic_bool& is_running);
    void process_message(const ReadingMessage& reading);
    void process_temperature_reading(const TemperatureReading& reading,
                                     std::string_view message);
    void process_rpm_reading(const RPMReading& reading,
                             std::string_view message);
    void process_voltage_reading(const VoltageReading& reading,
                                 std::string_view message);
    void process_speed_reading(const SpeedReading& reading,
                               std::string_view message);
    void process_unknown_reading(const TemperatureReading& reading,
                                 std::string_view message);

    DiagnosticEngine m_engine;
    RuleGenerator m_generator;
    ThreadHandler m_handler;
    int m_battery_voltage_anomalies {0};
    int m_coolant_temperature_anomalies {0};
    
    TemperatureRules m_temperature_rules {};
    VoltageRules m_voltage_rules {};
    FloatRulePtr m_rmp_deviation_rule {};
    IntRulePtr m_battery_voltage_anomalies_rule {};
    IntRulePtr m_coolant_temperature_anomalies_rule {};
};

#endif
