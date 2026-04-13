#pragma once

#include "smart_drone/GraphicalUI.hpp"
#include "smart_drone/ISensor.hpp"
#include "smart_drone/IFlightModeLogic.hpp"
#include "smart_drone/AltitudeHoldModeLogic.hpp"
#include "smart_drone/ManualModeLogic.hpp"
#include "smart_drone/MotorController.hpp"
#include "smart_drone/SystemState.hpp"
#include "smart_drone/UserInput.hpp"

class ControlLoop
{
public:
    ControlLoop(ISensor &sensor_, GraphicalUI &ui_);
    void Tick(float dt);
    void UpdateFlightModeIfNeeded();
    bool IsRunning() const;

private:
    ISensor &sensor;
    GraphicalUI &ui;

    AltitudeHoldModeLogic altitudeHoldModeLogic;
    ManualModeLogic manualModeLogic;

    IFlightModeLogic* selectedMode{&altitudeHoldModeLogic};
    UserInput::FlightMode currentMode{UserInput::FlightMode::AltitudeHold};

    UserInput userInput{};
    SystemState state{};
    MotorThrustCommand command{};
    MotorController motorController{};
    bool running{true};
    float totalThrust{9.81f};
    float estimatedVerticalVelocity{0.0f};
    int maxProcessingTimeMicroseconds{1500};
};
