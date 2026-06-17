#pragma once
#include "vehicle_data.h"
#include <cstdint>

struct SafetyStatus {
    bool overspeed;
    bool low_fuel;
    bool engine_overheat;
    bool high_rpm;
};

// Evaluates a VehicleState against configurable safety thresholds.
class SafetyMonitor {
public:
    static constexpr float    kDefaultSpeedLimit  = 120.0f;  // km/h
    static constexpr float    kDefaultFuelWarning = 0.15f;   // 15 %
    static constexpr float    kDefaultTempWarning = 105.0f;  // °C
    static constexpr uint16_t kDefaultRpmLimit    = 6500u;

    explicit SafetyMonitor(
        float    speed_limit_kmh = kDefaultSpeedLimit,
        float    fuel_warning    = kDefaultFuelWarning,
        float    temp_warning_c  = kDefaultTempWarning,
        uint16_t rpm_limit       = kDefaultRpmLimit);

    SafetyStatus evaluate(const VehicleState& state) const;

    bool isOverspeed    (const VehicleState& state) const;
    bool isLowFuel      (const VehicleState& state) const;
    bool isOverheat     (const VehicleState& state) const;
    bool isHighRpm      (const VehicleState& state) const;

private:
    float    speed_limit_kmh_;
    float    fuel_warning_;
    float    temp_warning_c_;
    uint16_t rpm_limit_;
};
