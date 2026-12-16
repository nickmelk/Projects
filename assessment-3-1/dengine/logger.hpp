#ifndef LOGGER_HPP
#define LOGGER_HPP

#include "dengine_constants.hpp"
#include "file_handler.hpp"

#include <chrono>
#include <iostream>
#include <string_view>
#include <utility>

inline std::ostream& operator<<(std::ostream& out, const std::pair<unsigned int, float>& p)
{
    out << '(' << p.first << ", " << p.second << ')';
    return out;
}

template <typename T>
class Logger
{
public:
    virtual ~Logger() = default;
    virtual void log(T value, std::string_view msg, dengine::LogLevel level) = 0;
    virtual void set_log_level(dengine::LogLevel level) = 0;
};

template <typename T>
class ConsoleLogger : public Logger<T>
{
public:
    explicit ConsoleLogger(dengine::LogLevel level);
    void log(T value, std::string_view msg, dengine::LogLevel level) override;
    void set_log_level(dengine::LogLevel level) override;

private:
    dengine::LogLevel m_level {dengine::LogLevel::info};
};

template <typename T>
class FileLogger : public Logger<T>
{
public:
    explicit FileLogger(dengine::LogLevel level, const char* log_file);
    void log(T value, std::string_view msg, dengine::LogLevel level) override;
    void set_log_level(dengine::LogLevel level) override;

private:
    FileHandler m_handler;
    dengine::LogLevel m_level {};
};

template <typename T>
ConsoleLogger<T>::ConsoleLogger(dengine::LogLevel level)
    : m_level {level}
{

}

template <typename T>
void ConsoleLogger<T>::set_log_level(dengine::LogLevel level)
{
    if (level != m_level)
        m_level = level;
}

template <typename T>
void ConsoleLogger<T>::log(T value, std::string_view msg, dengine::LogLevel level)
{
    const auto now {std::chrono::system_clock().now()};
    const auto time {std::chrono::system_clock::to_time_t(now)};
    std::cerr << std::put_time(std::localtime(&time), "%F %T: ")
              << '[' << dengine::log_level_messages.at(level) << "] "
              << msg << " (" << value << ")\n";
}

template <typename T>
FileLogger<T>::FileLogger(dengine::LogLevel level, const char* log_file)
    : m_handler {log_file}, m_level {level}
{

}

template <typename T>
void FileLogger<T>::set_log_level(dengine::LogLevel level)
{
    if (level != m_level)
        m_level = level;
}

template <typename T>
void FileLogger<T>::log(T value, std::string_view msg, dengine::LogLevel level)
{
    const auto now {std::chrono::system_clock().now()};
    const auto time {std::chrono::system_clock::to_time_t(now)};
    m_handler.log_file() << std::put_time(std::localtime(&time), "%F %T: ")
                         << '[' << dengine::log_level_messages.at(level) << "] "
                         << msg << " (" << value << ")\n";
    m_handler.log_file().flush();
}

namespace dlog
{
    inline ConsoleLogger<unsigned int> uint_logger {dengine::LogLevel::info};
    inline ConsoleLogger<int> int_logger {dengine::LogLevel::info};
    inline ConsoleLogger<std::pair<unsigned int, float>> pair_logger {dengine::LogLevel::info};
    inline ConsoleLogger<float> float_logger {dengine::LogLevel::info};
}

#endif
