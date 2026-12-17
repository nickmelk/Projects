#include "message_processor.hpp"

#include "../../common/constants.hpp"
#include "../../protobuf/schema.pb.h"
#include "../../common/message.hpp"
#include "../thread_handler/thread_handler.hpp"
#include "../shared_message_queue/shared_message_queue.hpp"

#include "assessment-3-1/dengine/constants.hpp"
#include "assessment-3-1/dengine/diagnostic_engine.hpp"
#include "assessment-3-1/dengine/rule_generator.hpp"
#include "assessment-3-1/dengine/logger.hpp"
#include "assessment-3-1/dengine/formatter.hpp"

#include <atomic>
#include <functional>
#include <iostream>
#include <memory>
#include <string>

void MessageProcessor::start(SharedMessageQueue& queue,
    const std::atomic_bool& is_running)
{
    m_handler = ThreadHandler {&MessageProcessor::loop, this, std::ref(queue),
        std::cref(is_running)};
}

void MessageProcessor::loop(SharedMessageQueue& queue,
    const std::atomic_bool& is_running)
{
    while (is_running)
        if (const auto message {queue.pop()}; message)
            parse_reading(*message);
}

void MessageProcessor::parse_reading(const ReadingMessage& reading)
{
    switch (reading.reading_case())
    {
    case ReadingMessage::kTemperatureReading:
        parse_temperature_reading(reading.temperature_reading(),
            reading.message());
        break;
    case ReadingMessage::kRpmReading:
        parse_rpm_reading(reading.rpm_reading(), reading.message());
        break;
    case ReadingMessage::kVoltageReading:
        parse_voltage_reading(reading.voltage_reading(), reading.message());
        break;
    case ReadingMessage::kSpeedReading:
        dlog::file_logger.log(Formatter::format(reading.speed_reading().value(),
            reading.message()), dengine::LogLevel::info);
        break;
    default:
        dlog::file_logger.log(Formatter::format(reading.temperature_reading().value(),
            reading.message()), dengine::LogLevel::error);
        break;
    }
}

void MessageProcessor::parse_temperature_reading(
    const TemperatureReading& reading, std::string_view message)
{
    switch (reading.type())
    {
    case TemperatureReading_Type_ENGINE_TEMPERATURE:
    {
        auto rule_et {m_generator.make_in_range(
            constants::min_engine_temperature,
            constants::max_engine_temperature, message,
            dengine::LogLevel::warning, dlog::file_logger)};
        auto rdet {reading.value()};
        auto result {m_engine.evaluate(rdet, *rule_et)};
        if (!result)
        {
            auto rule_ct_anomalies {m_generator.make_anomalies(
                constants::max_coolant_temperature_failures,
                message, dengine::LogLevel::error, dlog::file_logger)};
            m_engine.evaluate(m_coolant_temperature_failures, *rule_ct_anomalies);
        }
        break;
    }
    case TemperatureReading_Type_GEARBOX_TEMPERATURE:
    {
        auto rule_gt {m_generator.make_in_range(
            constants::min_gearbox_temperature,
            constants::max_gearbox_temperature, message,
            dengine::LogLevel::warning, dlog::file_logger)};
        auto rdgt {reading.value()};
        m_engine.evaluate(rdgt, *rule_gt);
        break;
    }
    case TemperatureReading_Type_COOLANT_TEMPERATURE:
    {
        auto rule_ct {m_generator.make_in_range(
            constants::min_coolant_temperature,
            constants::max_coolant_temperature, message,
            dengine::LogLevel::warning, dlog::file_logger)};
        auto rdct {reading.value()};
        auto result {m_engine.evaluate(rdct, *rule_ct)};
        if (!result)
            ++m_coolant_temperature_failures;
        else
            m_coolant_temperature_failures = 0;
        break;
    }
    default:
        auto rule_tmp {m_generator.make_in_range(
            constants::min_engine_temperature,
            constants::max_engine_temperature, message,
            dengine::LogLevel::warning, dlog::file_logger)};
        auto rdt {reading.value()};
        m_engine.evaluate(rdt, *rule_tmp);
        break;
    }
}

void MessageProcessor::parse_rpm_reading(const RPMReading& reading,
    std::string_view message)
{
    auto rule_rmp {m_generator.make_deviation(constants::max_rpm_deviation,
        message, dengine::LogLevel::error, dlog::file_logger)};
    auto rdrpm {std::abs(std::stof(reading.raw_value())-reading.value())};
    m_engine.evaluate(rdrpm, *rule_rmp);
}

void MessageProcessor::parse_voltage_reading(const VoltageReading& reading,
    std::string_view message)
{
    if (reading.type() == VoltageReading_Type_BATTERY_VOLTAGE)
    {
        auto rule_v {m_generator.make_in_range(constants::min_battery_voltage,
            constants::max_battery_voltage, message,
            dengine::LogLevel::warning, dlog::file_logger)};
        auto rdv {reading.value()};
        auto result {m_engine.evaluate(rdv, *rule_v)};
        if (!result)
        {
            ++m_battery_voltage_failures;
            auto rule_v_anomalies {m_generator.make_anomalies(
                constants::max_battery_voltage_failures,
                message, dengine::LogLevel::error, dlog::file_logger)};
            m_engine.evaluate(m_battery_voltage_failures, *rule_v_anomalies);
        }
        else
            m_battery_voltage_failures = 0;
    }
    else
    {
        auto rule_v {m_generator.make_in_range(constants::min_can_voltage,
            constants::max_can_voltage, message,
            dengine::LogLevel::warning, dlog::file_logger)};
        auto rdv {reading.value()};
        m_engine.evaluate(rdv, *rule_v);
    }
}
