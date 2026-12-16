#ifndef MESSAGE_PROCESSOR_HPP
#define MESSAGE_PROCESSOR_HPP

#include "../../protobuf/schema.pb.h"
#include "../../common/message.hpp"
#include "../shared_message_queue/shared_message_queue.hpp"
#include "../thread_handler/thread_handler.hpp"

#include "assessment-3-1/dengine/diagnostic_engine.hpp"
#include "assessment-3-1/dengine/rule_generator.hpp"

#include <atomic>
#include <string_view>

class MessageProcessor
{
public:
    constexpr static std::string_view unknown_reading {"Unknown reading"};

    void start(SharedMessageQueue& queue, const std::atomic_bool& is_running);

private:
    void loop(SharedMessageQueue& queue, const std::atomic_bool& is_running);
    void parse_reading(const ReadingMessage& reading);
    void parse_temperature_reading(const TemperatureReading& reading, std::string_view message);
    void parse_rpm_reading(const RPMReading& reading, std::string_view message);
    void parse_voltage_reading(const VoltageReading& reading, std::string_view message);

    DiagnosticEngine m_engine;
    RuleGenerator m_generator;
    ThreadHandler m_handler;
    int m_battery_voltage_failures {0};
    int m_coolant_temperature_failures {0};
};

#endif
