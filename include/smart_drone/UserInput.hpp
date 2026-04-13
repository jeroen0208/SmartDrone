#pragma once

struct UserInput
{
    float targetAltitude{250.0f};
    enum class FlightMode
    {
        AltitudeHold,
        Manual
    } selectedMode {FlightMode::AltitudeHold};
};