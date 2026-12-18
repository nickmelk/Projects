#ifndef SENSOR_READING_HPP
#define SENSOR_READING_HPP

#include <string_view>

template<typename T>
struct SensorReading
{
    T value {};
    std::string_view message {};
};

#endif
