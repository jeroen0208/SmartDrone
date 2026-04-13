#include "smart_drone/MotorController.hpp"

MotorController::MotorController() = default;

void MotorController::ApplyMotorCommand(MotorThrustCommand command)
{
    currentCommand = command;
}

float MotorController::GetTotalThrust() const
{
    return currentCommand.motor1Thrust
        + currentCommand.motor2Thrust
        + currentCommand.motor3Thrust
        + currentCommand.motor4Thrust;
}
