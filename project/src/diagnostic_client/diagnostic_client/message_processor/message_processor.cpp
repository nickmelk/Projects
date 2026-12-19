#include "message_processor.hpp"

#include "../../common/constants.hpp"
#include "../../protobuf/schema.pb.h"
#include "../shared_message_queue/shared_message_queue.hpp"
#include "../thread_handler/thread_handler.hpp"

#include "assessment-3-1/dengine/constants.hpp"
#include "assessment-3-1/dengine/diagnostic_engine.hpp"
#include "assessment-3-1/dengine/formatter.hpp"
#include "assessment-3-1/dengine/logger.hpp"
#include "assessment-3-1/dengine/rule_generator.hpp"
#include "assessment-3-1/dengine/sensor_reading.hpp"

#include <atomic>
#include <cmath>
#include <functional>
#include <iostream>
#include <memory>
#include <string>

void MessageProcessor::start(SharedMessageQueue& queue,
    const std::atomic_bool& is_running)
{
    for (int i {0}; i < constants::temperature_reading_types; ++i)
    {
        m_temperature_rules[i] = m_generator.make_in_range(
            constants::temperature_mins[i],
            constants::temperature_maxs[i],
            constants::temperature_warnings[i],
            dengine::LogLevel::warning,
            dlog::file_logger
        );
    }
    for (int i {0}; i < constants::voltage_reading_types; ++i)
    {
        m_voltage_rules[i] = m_generator.make_in_range(
            constants::voltage_mins[i],
            constants::voltage_maxs[i],
            constants::voltage_warnings[i],
            dengine::LogLevel::warning,
            dlog::file_logger
        );
    }
    m_rmp_rule = m_generator.make_deviation(constants::max_rpm_deviation,
        constants::error_normalization, dengine::LogLevel::error,
        dlog::file_logger);
    m_ct_anomalies_rule = m_generator.make_anomalies(
        constants::max_coolant_temperature_anomalies,
        constants::error_engine_failure,
        dengine::LogLevel::error,
        dlog::file_logger
    );
    m_bv_anomalies_rule = m_generator.make_anomalies(
        constants::max_battery_voltage_anomalies,
        constants::error_battery_failure,
        dengine::LogLevel::error,
        dlog::file_logger
    );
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
        parse_speed_reading(reading.speed_reading(), reading.message());
        break;
    default:
        parse_unknown_reading(reading.temperature_reading(), reading.message());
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
        SensorReading<int> etr {reading.value(), message};
        auto result {m_engine.evaluate(
            etr,
            *m_temperature_rules[TemperatureReading_Type_ENGINE_TEMPERATURE]
        )};
        if (!result)
            m_engine.evaluate(
                m_coolant_temperature_failures, *m_ct_anomalies_rule
            );
        break;
    }
    case TemperatureReading_Type_GEARBOX_TEMPERATURE:
    {
        SensorReading<int> gtr {reading.value(), message};
        m_engine.evaluate(
            gtr,
            *m_temperature_rules[TemperatureReading_Type_GEARBOX_TEMPERATURE]
        );
        break;
    }
    case TemperatureReading_Type_COOLANT_TEMPERATURE:
    {
        SensorReading<int> ctr {reading.value(), message};
        auto result {m_engine.evaluate(
            ctr,
            *m_temperature_rules[TemperatureReading_Type_COOLANT_TEMPERATURE]
        )};
        if (!result)
            ++m_coolant_temperature_failures;
        else
            m_coolant_temperature_failures = 0;
        break;
    }
    default:
        SensorReading<int> ur {reading.value(), message};
        m_engine.evaluate(
            ur, *m_temperature_rules[TemperatureReading_Type_ENGINE_TEMPERATURE]
        );
        break;
    }
}

void MessageProcessor::parse_rpm_reading(const RPMReading& reading,
    std::string_view message)
{
    auto deviation {std::abs(std::stof(reading.raw_value())-reading.value())};
    SensorReading<float> rpmr {deviation, message};
    m_engine.evaluate(rpmr, *m_rmp_rule);
}

void MessageProcessor::parse_voltage_reading(const VoltageReading& reading,
    std::string_view message)
{
    if (reading.type() == VoltageReading_Type_BATTERY_VOLTAGE)
    {
        SensorReading<float> bvr {reading.value(), message};
        auto result {m_engine.evaluate(
            bvr, *m_voltage_rules[VoltageReading_Type_BATTERY_VOLTAGE]
        )};
        if (!result)
        {
            ++m_battery_voltage_failures;
            m_engine.evaluate(m_battery_voltage_failures, *m_bv_anomalies_rule);
        }
        else
            m_battery_voltage_failures = 0;
    }
    else
    {
        SensorReading<float> canvr {reading.value(), message};
        m_engine.evaluate(
            canvr, *m_voltage_rules[VoltageReading_Type_CAN_VOLTAGE]
        );
    }
}

void MessageProcessor::parse_speed_reading(const SpeedReading& reading,
    std::string_view message)
{
    SensorReading<unsigned int> sr {reading.value(), message};
    dlog::file_logger.log(Formatter::format(sr), dengine::LogLevel::info);
}

void MessageProcessor::parse_unknown_reading(const TemperatureReading& reading,
    std::string_view message)
{
    SensorReading<int> ur {reading.value(), message};
    dlog::file_logger.log(Formatter::format(ur), dengine::LogLevel::error);
}
