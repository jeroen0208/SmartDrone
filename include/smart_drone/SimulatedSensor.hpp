#pragma once

#include "ISensor.hpp"

class SimulatedSensor : public ISensor
{
public:
    SimulatedSensor() = default;
    SensorSnapshot CreateSnapshot() const override;
};
