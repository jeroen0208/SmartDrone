#include "smart_drone/SimulatedSensor.hpp"
#include "smart_drone/PhysicsModel.hpp"

SensorSnapshot SimulatedSensor::CreateSnapshot() const
{
    SensorSnapshot snapshot{};
    snapshot.altitude = PhysicsModel::GetAltitude();
    snapshot.accelZ = PhysicsModel::GetVerticalAcceleration();
    return snapshot;
}
