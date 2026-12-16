#ifndef SIGNAL_VALIDATOR_HPP
#define SIGNAL_VALIDATOR_HPP

template <typename T, T Min, T Max>
class SignalValidator
{
public:
    bool validate(T value)
    {
        return value >= Min && value <= Max;
    }
};

#endif
