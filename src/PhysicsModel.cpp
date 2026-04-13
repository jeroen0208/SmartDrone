#include "smart_drone/PhysicsModel.hpp"

float PhysicsModel::altitude = 0.0f;
float PhysicsModel::verticalVelocity = 0.0f;
float PhysicsModel::verticalAcceleration = 0.0f;

void PhysicsModel::Step(float totalThrust, float dt)
{
    if (dt <= 0.0f)
    {
        return;
    }

    verticalAcceleration = (totalThrust / kMass) - kGravity;
    verticalVelocity += verticalAcceleration * dt;
    altitude += verticalVelocity * dt;

    if (altitude < 0.0f)
    {
        altitude = 0.0f;
        verticalVelocity = 0.0f;
    }
}

float PhysicsModel::GetAltitude()
{
    return altitude;
}

float PhysicsModel::GetVerticalVelocity()
{
    return verticalVelocity;
}

float PhysicsModel::GetVerticalAcceleration()
{
    return verticalAcceleration;
}
