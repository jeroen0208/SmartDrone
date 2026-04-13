#include "smart_drone/ManualModeLogic.hpp"

MotorThrustCommand ManualModeLogic::ComputeMotorCommand(SystemState state, SensorSnapshot snapshot, float dt)
{
    // In manual mode, we simply return a fixed thrust command based on the target altitude.
    // This is a placeholder implementation. In a real application, you would likely want to
    // allow the user to specify the thrust directly or use a different control strategy.
    MotorThrustCommand command{};
    return command;
}

void ManualModeLogic::OnEnter(SystemState state)
{
    // No specific action needed on enter for manual mode
}

void ManualModeLogic::OnExit()
{
    // No specific action needed on exit for manual mode
}