#include "smart_drone/PIDController.hpp"

#include <algorithm>

PIDController::PIDController(float kp_, float ki_, float kd_)
    : kp(kp_), ki(ki_), kd(kd_), integral(0.0f), previousError(0.0f)
{
}

void PIDController::SetGains(float kp_, float ki_, float kd_)
{
    kp = kp_;
    ki = ki_;
    kd = kd_;
}

float PIDController::Compute(float setpoint, float measuredValue, float dt)
{
    if (dt <= 0.0f)
    {
        return 0.0f;
    }

    constexpr float kIntegralLimit = 8.0f;

    float error = setpoint - measuredValue;
    integral += error * dt;
    integral = std::clamp(integral, -kIntegralLimit, kIntegralLimit);
    float derivative = (error - previousError) / dt;
    previousError = error;

    return kp * error + ki * integral + kd * derivative;
}

void PIDController::Reset()
{
    integral = 0.0f;
    previousError = 0.0f;
}