#pragma once

#include "IFlightModeLogic.hpp"

class ManualModeLogic : public IFlightModeLogic
{
public:
    ManualModeLogic() = default;
    MotorThrustCommand ComputeMotorCommand(SystemState state, SensorSnapshot snapshot, float dt) override;
    void OnEnter(SystemState state) override;
    void OnExit() override;

};