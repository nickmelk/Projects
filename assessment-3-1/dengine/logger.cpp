#include "logger.hpp"

#include "constants.hpp"

#include <chrono>
#include <iomanip>
#include <iostream>
#include <string_view>

LoggerBase::LoggerBase(dengine::LogLevel level)
    : m_level {level}
{

}

void LoggerBase::set_log_level(dengine::LogLevel level)
{
    if (level != m_level)
        m_level = level;
}

void ConsoleLogger::log(std::string_view message, dengine::LogLevel level)
{
    if (level < m_level)
        return;
    const auto now {std::chrono::system_clock().now()};
    const auto time {std::chrono::system_clock::to_time_t(now)};
    std::cerr << std::put_time(std::localtime(&time), "%F %T:");
    std::cerr << " [" << dengine::log_level_messages.at(level) << "]: ";
    std::cerr << message << '\n';
}

FileLogger::FileLogger(dengine::LogLevel level, const char* log_file)
    : LoggerBase {level}, m_handler {log_file}
{

}

void FileLogger::log(std::string_view message, dengine::LogLevel level)
{
    if (level < m_level)
        return;
    const auto now {std::chrono::system_clock().now()};
    const auto time {std::chrono::system_clock::to_time_t(now)};
    m_handler.log_file() << std::put_time(std::localtime(&time), "%F %T:");
    m_handler.log_file() << " [" << dengine::log_level_messages.at(level) << "]: ";
    m_handler.log_file() << message << '\n';
    m_handler.log_file().flush();
}
