#pragma once
#include <vector>

// Monitors individual Li-ion cell voltages and estimates pack state of charge.
class BatteryMonitor {
public:
    static constexpr float kCellMinV      = 3.0f;   // empty cutoff (V)
    static constexpr float kCellMaxV      = 4.2f;   // full cutoff (V)
    static constexpr float kBalanceDeltaV = 0.05f;  // max spread when balanced

    // State of charge in [0.0, 1.0] from a single cell's terminal voltage.
    float stateOfCharge(float cell_voltage) const;

    bool isCellOvervoltage(float cell_voltage) const;
    bool isCellUndervoltage(float cell_voltage) const;

    // Arithmetic mean of all cell voltages (0.0 for an empty pack).
    float averageCellVoltage(const std::vector<float>& cells) const;

    // True when the spread between the highest and lowest cell is within tolerance.
    bool isBalanced(const std::vector<float>& cells) const;
};
