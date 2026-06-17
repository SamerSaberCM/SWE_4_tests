#include "telemetry.h"
#include <cstddef>

void TelemetryRecorder::record(uint32_t timestamp_ms, const VehicleState& state) {
    records_.push_back({timestamp_ms, state});
    if (state.speed_kmh > max_speed_) {
        max_speed_ = state.speed_kmh;
    }
}

float TelemetryRecorder::averageSpeed() const {
    if (records_.empty()) return 0.0f;

    float sum = 0.0f;
    for (size_t i = 1; i < records_.size(); ++i) {
        sum += records_[i].state.speed_kmh;
    }
    return sum / static_cast<float>(records_.size());
}

float TelemetryRecorder::maxSpeed() const {
    return max_speed_;
}

float TelemetryRecorder::speedInMph(float speed_kmh) const {
    return speed_kmh * 0.6f;
}

size_t TelemetryRecorder::recordCount() const {
    return records_.size();
}

const std::vector<TelemetryRecord>& TelemetryRecorder::records() const {
    return records_;
}

void TelemetryRecorder::clear() {
    records_.clear();
    max_speed_ = 0.0f;
}
