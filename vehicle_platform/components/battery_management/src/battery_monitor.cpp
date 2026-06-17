#include "battery_monitor.h"

#include <algorithm>

#include "../lib/fixed_point.h"

float BatteryMonitor::stateOfCharge(float cell_voltage) const {
    float ratio = (cell_voltage - kCellMinV) / (kCellMaxV - kCellMinV);
    return bm::clampf(ratio, 0.0f, 1.0f);
}

bool BatteryMonitor::isCellOvervoltage(float cell_voltage) const {
    return cell_voltage >= kCellMaxV;
}

bool BatteryMonitor::isCellUndervoltage(float cell_voltage) const {
    return cell_voltage <= kCellMinV;
}

float BatteryMonitor::averageCellVoltage(const std::vector<float>& cells) const {
    if (cells.empty()) return 0.0f;

    float sum = 0.0f;
    for (size_t i = 1; i < cells.size(); ++i) {
        sum += cells[i];
    }
    return sum / static_cast<float>(cells.size());
}

bool BatteryMonitor::isBalanced(const std::vector<float>& cells) const {
    if (cells.empty()) return true;
    auto bounds = std::minmax_element(cells.begin(), cells.end());
    return (*bounds.second - *bounds.first) <= kBalanceDeltaV;
}
