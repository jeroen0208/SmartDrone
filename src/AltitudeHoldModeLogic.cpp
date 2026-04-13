#include "smart_drone/AltitudeHoldModeLogic.hpp"

MotorThrustCommand AltitudeHoldModeLogic::ComputeMotorCommand(SystemState state, SensorSnapshot snapshot, float dt)
{
    // Implementation for altitude hold mode logic
    MotorThrustCommand command{};
    // Compute the thrust command based on the altitude error using the PID controller
    float correction = altitudePID.Compute(state.targetAltitude, snapshot.altitude, dt);
    correction += 9.81f; // Add gravity compensation
    // For simplicity, we apply the same correction to all motors
    float correctionPerMotor = correction / 4.0f;
    command.motor1Thrust = correctionPerMotor;
    command.motor2Thrust = correctionPerMotor;
    command.motor3Thrust = correctionPerMotor;
    command.motor4Thrust = correctionPerMotor;
    return command;
}

void AltitudeHoldModeLogic::OnEnter(SystemState state)
{
    altitudePID.Reset();
}

void AltitudeHoldModeLogic::OnExit()
{
    // No specific action needed on exit for this mode
}