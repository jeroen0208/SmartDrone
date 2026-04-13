#pragma once

#include "smart_drone/MotorThrustCommand.hpp"

class MotorController
{
public:
    MotorController();
    void ApplyMotorCommand(MotorThrustCommand command);
    float GetTotalThrust() const;

private:
    MotorThrustCommand currentCommand{};
};
