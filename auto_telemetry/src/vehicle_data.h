#pragma once
#include <cstdint>

// Core data structures shared across the telemetry subsystem.

struct VehicleState {
    float    speed_kmh;      // Current vehicle speed in km/h  [0, 300]
    uint16_t rpm;            // Engine RPM                     [0, 8000]
    float    fuel_level;     // Normalised fuel level          [0.0, 1.0]
    float    engine_temp_c;  // Engine coolant temperature °C  [-40, 150]
    bool     engine_on;
};

struct TelemetryRecord {
    uint32_t     timestamp_ms;
    VehicleState state;
};
