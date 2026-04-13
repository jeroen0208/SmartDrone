#pragma once

#include "MotorThrustCommand.hpp"
#include "SystemState.hpp"
#include "SensorSnapshot.hpp"

class IFlightModeLogic
{
public:
    virtual ~IFlightModeLogic() = default;
    virtual MotorThrustCommand ComputeMotorCommand(SystemState state, SensorSnapshot snapshot, float dt) = 0;
    virtual void OnEnter(SystemState state) = 0;
    virtual void OnExit() = 0;
};