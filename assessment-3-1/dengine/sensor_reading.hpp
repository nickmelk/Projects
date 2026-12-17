#ifndef SENSOR_READING_HPP
#define SENSOR_READING_HPP

#include <string>

template<typename T>
struct SensorReading
{
    T value {};
    std::string name {};
};

#endif
