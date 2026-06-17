#include "charge_controller.h"

bool ChargeController::shouldCharge(float soc) const {
    return soc < kTargetSoc;
}

float ChargeController::maxChargeCurrent(float soc, float pack_temp_c) const {
    if (soc >= 1.0f) {
        return 0.0f;
    }
    if (pack_temp_c > kDerateTempC) {
        return kMaxCurrentA * 0.5f;
    }
    return kMaxCurrentA;
}
