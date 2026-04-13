#include "smart_drone/ControlLoop.hpp"
#include <algorithm>
#include <iostream>
#include "smart_drone/PhysicsModel.hpp"

ControlLoop::ControlLoop(ISensor &sensor_, GraphicalUI &ui_)
    : sensor(sensor_), ui(ui_)
{
    if (!ui.Initialize())
    {
        std::cerr << "Failed to create graphical UI window.\n";
        running = false;
    }
}

void ControlLoop::Tick(float dt)
{
    if (!running || dt <= 0.0f)
    {
        return;
    }

    ui.ProcessMessages(maxProcessingTimeMicroseconds);
    if (!ui.IsRunning())
    {
        running = false;
        return;
    }

    if (ui.ConsumeLatestUserInput(userInput))
    {
        UpdateFlightModeIfNeeded();
    }

    state.targetAltitude = userInput.targetAltitude;

    if (ui.IsSimulationPaused())
    {
        ui.Render(state);
        return;
    }

    SensorSnapshot snapshot = sensor.CreateSnapshot();

    command = selectedMode->ComputeMotorCommand(state, snapshot, dt);
    motorController.ApplyMotorCommand(command);

    totalThrust = motorController.GetTotalThrust();
    totalThrust = std::clamp(totalThrust, 0.0f, 30.0f);

    PhysicsModel::Step(totalThrust, dt);
    snapshot = sensor.CreateSnapshot();

    state.currentAltitude = snapshot.altitude;
    ui.Render(state);
}

void ControlLoop::UpdateFlightModeIfNeeded()
{
    UserInput::FlightMode requestedMode = userInput.selectedMode;

    if (requestedMode == currentMode)
    {
        return;
    }

    selectedMode->OnExit();

    switch (requestedMode)
    {
    case UserInput::FlightMode::AltitudeHold:
        selectedMode = &altitudeHoldModeLogic;
        userInput.targetAltitude = state.currentAltitude;
        state.targetAltitude = state.currentAltitude;
        break;
    case UserInput::FlightMode::Manual:
        selectedMode = &manualModeLogic;
        break;
    default:
        std::cerr << "Unknown flight mode requested!\n";
        return;
    }

    currentMode = requestedMode;
    state.currentMode = static_cast<SystemState::FlightMode>(requestedMode);
    std::cout << "[UI    ] Switched to " << (currentMode == UserInput::FlightMode::AltitudeHold ? "Altitude Hold" : "Manual") << " mode\n";
    selectedMode->OnEnter(state);
}

bool ControlLoop::IsRunning() const
{
    return running;
}
