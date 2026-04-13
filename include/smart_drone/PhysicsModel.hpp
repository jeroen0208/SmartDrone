#pragma once

class PhysicsModel
{
public:
    PhysicsModel() = delete;

    static void Step(float totalThrust, float dt);
    static float GetAltitude();
    static float GetVerticalVelocity();
    static float GetVerticalAcceleration();

private:
    static float altitude;
    static float verticalVelocity;
    static float verticalAcceleration;

    static constexpr float kGravity = 9.81f;
    static constexpr float kMass = 1.0f;
};
