#ifndef LOGGER_HPP
#define LOGGER_HPP

#include "constants.hpp"
#include "file_handler.hpp"

#include <string_view>

class Logger
{
public:
    virtual ~Logger() = default;
    virtual void log(std::string_view message, dengine::LogLevel level) = 0;
    virtual void set_log_level(dengine::LogLevel level) = 0;
};

class LoggerBase : public Logger
{
public:
    explicit LoggerBase(dengine::LogLevel level = dengine::LogLevel::info);
    void set_log_level(dengine::LogLevel level) override;

protected:
    dengine::LogLevel m_level {};
};

class ConsoleLogger : public LoggerBase
{
public:
    using LoggerBase::LoggerBase;

    void log(std::string_view msg, dengine::LogLevel level) override;
};

class FileLogger : public LoggerBase
{
public:
    explicit FileLogger(dengine::LogLevel level, const char* log_file);
    void log(std::string_view msg, dengine::LogLevel level) override;

private:
    FileHandler m_handler;
};

namespace dlog
{
    inline ConsoleLogger console_logger {};
    inline FileLogger file_logger {
        dengine::LogLevel::warning, dengine::log_file
    };
}

#endif
