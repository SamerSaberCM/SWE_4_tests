#include <iomanip>
#include <iostream>
#include "safety_monitor.h"
#include "telemetry.h"

int main() {
    TelemetryRecorder recorder;
    SafetyMonitor     monitor;

    struct Sample { float speed; uint16_t rpm; float fuel; float temp; };
    const Sample samples[] = {
        {  80.0f, 2200, 0.85f,  87.0f },
        { 100.0f, 2800, 0.80f,  90.0f },
        { 120.0f, 3200, 0.60f,  98.0f },
        { 135.0f, 3800, 0.40f, 108.0f },
        {  90.0f, 2600, 0.14f,  95.0f },
    };

    uint32_t ts = 0;
    for (const auto& s : samples) {
        VehicleState vs{s.speed, s.rpm, s.fuel, s.temp, true};
        recorder.record(ts, vs);
        ts += 5000;

        SafetyStatus st = monitor.evaluate(vs);
        std::cout << "spd=" << std::setw(5) << s.speed
                  << " rpm=" << std::setw(4) << s.rpm
                  << " fuel=" << std::setw(4) << (s.fuel * 100.0f) << "%"
                  << " temp=" << std::setw(5) << s.temp << "°C"
                  << (st.overspeed      ? "  [OVERSPEED]"  : "")
                  << (st.low_fuel       ? "  [LOW_FUEL]"   : "")
                  << (st.engine_overheat? "  [OVERHEAT]"   : "")
                  << (st.high_rpm       ? "  [HIGH_RPM]"   : "")
                  << "\n";
    }

    std::cout << "\n--- Session summary ---\n"
              << "  Records       : " << recorder.recordCount()  << "\n"
              << "  Average speed : " << recorder.averageSpeed() << " km/h\n"
              << "  Max speed     : " << recorder.maxSpeed()     << " km/h\n"
              << "  Max speed mph : " << recorder.speedInMph(recorder.maxSpeed()) << "\n";

    return 0;
}
