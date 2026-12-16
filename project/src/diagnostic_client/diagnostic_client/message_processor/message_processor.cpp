#include "message_processor.hpp"

#include "../../protobuf/schema.pb.h"
#include "../../common/message.hpp"
#include "../thread_handler/thread_handler.hpp"
#include "../shared_message_queue/shared_message_queue.hpp"

#include "assessment-3-1/dengine/dengine_constants.hpp"
#include "assessment-3-1/dengine/diagnostic_engine.hpp"
#include "assessment-3-1/dengine/rule_generator.hpp"
#include "assessment-3-1/dengine/logger.hpp"

#include <atomic>
#include <functional>
#include <iostream>
#include <memory>
#include <string>
#include <type_traits>
#include <utility>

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
        {
            auto rule_tmp {m_generator.make_in_range(0, 130, reading.message(),
                dengine::LogLevel::warning,
                dlog::int_logger)};
            auto rdt {reading.temperature_reading().value()};
            m_engine.evaluate(rdt, *rule_tmp);
            break;
        }
    case ReadingMessage::kRpmReading:
        {
            auto rule_rmp {m_generator.make_deviation<std::pair<unsigned int, float>, std::common_type_t<unsigned int, float>>(100.0F, reading.message(),
                dengine::LogLevel::error, dlog::pair_logger)};
            std::pair<unsigned int, float> rdrpm {reading.rpm_reading().value(), std::stof(reading.rpm_reading().raw_value())};
            m_engine.evaluate(rdrpm, *rule_rmp);
            break;
        }
    case ReadingMessage::kVoltageReading:
        {
            auto rule_v {m_generator.make_in_range(4.8F, 5.2F, reading.message(),
                dengine::LogLevel::warning, dlog::float_logger)};
            auto rdv {reading.voltage_reading().value()};
            m_engine.evaluate(rdv, *rule_v);
            break;
        }
    case ReadingMessage::kSpeedReading:
        dlog::uint_logger.log(reading.speed_reading().value(), reading.message(), dengine::LogLevel::info);
        break;
    default:
        dlog::int_logger.log(reading.temperature_reading().value(), unknown_reading, dengine::LogLevel::error);
        break;
    }
}
