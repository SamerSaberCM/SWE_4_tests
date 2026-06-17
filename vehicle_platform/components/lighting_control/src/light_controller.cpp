#include "light_controller.h"

LightController::LightController() : headlamp_(kDarkLux, kBrightLux) {}

bool LightController::autoHeadlamp(float ambient_lux) {
    return headlamp_.update(ambient_lux);
}

bool LightController::indicatorOn(uint32_t time_ms, bool requested) const {
    if (!requested) return false;
    return (time_ms / kBlinkHalfMs) % 2 == 1;
}

int LightController::adaptiveBeam(float speed_kmh) const {
    float t = speed_kmh / kFullBeamSpeed;
    if (t < 0.0f) t = 0.0f;
    if (t > 1.0f) t = 1.0f;
    return static_cast<int>(t * kMaxBeam);
}

bool LightController::hazardActive(bool left, bool right) const {
    return left && right;
}

bool LightController::daytimeRunningLights(bool engine_on, bool headlamp_on) const {
    return engine_on && !headlamp_on;
}
