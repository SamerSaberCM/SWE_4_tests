#pragma once
#include "vehicle_data.h"
#include <vector>

// Records a sequence of VehicleState snapshots and provides session statistics.
class TelemetryRecorder {
public:
    void record(uint32_t timestamp_ms, const VehicleState& state);
    float averageSpeed() const;
    float maxSpeed() const;
    float speedInMph(float speed_kmh) const;
    void clear();

    size_t recordCount() const;
    const std::vector<TelemetryRecord>& records() const;

private:
    std::vector<TelemetryRecord> records_;
    float max_speed_ = 0.0f;
};
