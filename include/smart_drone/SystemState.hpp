#pragma once

struct SystemState
{
    float currentAltitude{0.0f};
    float targetAltitude{0.0f};
    enum class FlightMode
    {
        AltitudeHold,
        Manual
    } currentMode {FlightMode::AltitudeHold};
};
