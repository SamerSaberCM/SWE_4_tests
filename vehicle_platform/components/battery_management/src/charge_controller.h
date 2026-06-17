#pragma once

// Decides charging behaviour from pack state of charge and temperature.
class ChargeController {
public:
    static constexpr float kTargetSoc   = 0.80f;  // stop charging at 80%
    static constexpr float kMaxCurrentA = 32.0f;  // nominal charge current (A)
    static constexpr float kDerateTempC = 45.0f;  // derate at/above this temp (°C)

    // True while the pack is below the target SoC.
    bool shouldCharge(float soc) const;

    // Allowed charge current (A): 0 when full, derated to half when hot.
    float maxChargeCurrent(float soc, float pack_temp_c) const;
};
