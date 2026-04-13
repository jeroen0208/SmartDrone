#pragma once

class PIDController
{
public:
    PIDController(float kp_, float ki_, float kd_);

    void SetGains(float kp, float ki, float kd);
    float Compute(float setpoint, float measuredValue, float dt);
    void Reset();

private:
    float kp;
    float ki;
    float kd;

    float integral;
    float previousError;
};