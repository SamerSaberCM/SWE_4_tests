#pragma once

// Minimal proportional controller used by the climate_control component.
class Pid {
public:
    explicit Pid(float kp);

    // Unclamped control effort for the given setpoint and measurement.
    float control(float setpoint, float measured) const;

private:
    float kp_;
};
