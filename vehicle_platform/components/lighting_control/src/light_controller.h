#pragma once
#include <cstdint>

#include "../lib/debounce.h"

// Exterior lighting logic: automatic headlamps, indicators, adaptive beam,
// hazard and daytime running lights.
class LightController {
public:
    static constexpr float    kDarkLux       = 50.0f;   // headlamps on at/below
    static constexpr float    kBrightLux     = 100.0f;  // headlamps off at/above
    static constexpr uint32_t kBlinkHalfMs   = 500u;    // indicator half-period
    static constexpr float    kFullBeamSpeed = 120.0f;  // km/h for max beam
    static constexpr int      kMinBeam       = 40;      // % at standstill
    static constexpr int      kMaxBeam       = 100;     // % at full-beam speed

    LightController();

    // Stateful: ambient-light driven auto headlamp with hysteresis.
    bool autoHeadlamp(float ambient_lux);

    // Blinking indicator output; off entirely when not requested.
    bool indicatorOn(uint32_t time_ms, bool requested) const;

    // Adaptive beam reach scaled with speed, in [kMinBeam, kMaxBeam] %.
    int adaptiveBeam(float speed_kmh) const;

    // Hazard lights: both indicators requested together.
    bool hazardActive(bool left, bool right) const;

    // Daytime running lights: engine on and headlamps not already on.
    bool daytimeRunningLights(bool engine_on, bool headlamp_on) const;

private:
    Hysteresis headlamp_;
};
