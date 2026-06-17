#include "pid.h"

Pid::Pid(float kp) : kp_(kp) {}

float Pid::control(float setpoint, float measured) const {
    return kp_ * (setpoint - measured);
}
