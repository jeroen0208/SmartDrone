#pragma once

#include "IFlightModeLogic.hpp"
#include "PIDController.hpp"

class AltitudeHoldModeLogic : public IFlightModeLogic
{
public:
    AltitudeHoldModeLogic() = default;
    MotorThrustCommand ComputeMotorCommand(SystemState state, SensorSnapshot snapshot, float dt) override;
    void OnEnter(SystemState state) override;
    void OnExit() override;

private:
    PIDController altitudePID{1.2f, 0.0f, 5.2f};
};