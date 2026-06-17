#include <iostream>
#include <vector>

#include "components/battery_management/src/battery_monitor.h"
#include "components/battery_management/src/charge_controller.h"
#include "components/climate_control/src/cabin_climate.h"
#include "components/lighting_control/src/light_controller.h"

int main() {
    BatteryMonitor bms;
    ChargeController charger;
    CabinClimate climate;
    LightController lights;

    const std::vector<float> cells = {3.90f, 3.95f, 3.92f, 3.88f};
    std::cout << "--- battery_management ---\n"
              << "  avg cell V  : " << bms.averageCellVoltage(cells) << "\n"
              << "  SoC @3.9V   : " << bms.stateOfCharge(3.9f) << "\n"
              << "  balanced    : " << bms.isBalanced(cells) << "\n"
              << "  charge A    : " << charger.maxChargeCurrent(0.5f, 45.0f) << "\n";

    std::cout << "--- climate_control ---\n"
              << "  fan duty    : " << climate.fanDutyForError(27.0f, 22.0f) << "\n"
              << "  comfortable : " << climate.isComfortable(22.3f, 22.0f) << "\n"
              << "  cabin in F  : " << climate.celsiusToFahrenheit(22.0f) << "\n";

    std::cout << "--- lighting_control ---\n"
              << "  auto lamp   : " << lights.autoHeadlamp(40.0f) << "\n"
              << "  indicator   : " << lights.indicatorOn(0u, true) << "\n"
              << "  beam @60    : " << lights.adaptiveBeam(60.0f) << "\n";

    return 0;
}
