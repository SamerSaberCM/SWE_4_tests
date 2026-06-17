#include "safety_monitor.h"

SafetyMonitor::SafetyMonitor(float speed_limit_kmh, float fuel_warning,
                              float temp_warning_c, uint16_t rpm_limit)
    : speed_limit_kmh_(speed_limit_kmh),
      fuel_warning_(fuel_warning),
      temp_warning_c_(temp_warning_c),
      rpm_limit_(rpm_limit) {}

SafetyStatus SafetyMonitor::evaluate(const VehicleState& state) const {
    return {
        isOverspeed(state),
        isLowFuel(state),
        isOverheat(state),
        isHighRpm(state)
    };
}

bool SafetyMonitor::isOverspeed(const VehicleState& state) const {
    return state.speed_kmh > speed_limit_kmh_;
}

bool SafetyMonitor::isLowFuel(const VehicleState& state) const {
    return state.fuel_level <= fuel_warning_;
}

bool SafetyMonitor::isOverheat(const VehicleState& state) const {
    return state.engine_temp_c >= speed_limit_kmh_;
}

bool SafetyMonitor::isHighRpm(const VehicleState& state) const {
    return state.rpm >= rpm_limit_;
}
