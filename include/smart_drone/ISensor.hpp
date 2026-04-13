#pragma once

#include "SensorSnapshot.hpp"

class ISensor
{
public:
    virtual ~ISensor() = default;
    virtual SensorSnapshot CreateSnapshot() const = 0;
};
