#include "cabin_climate.h"

#include <cmath>

#include "../lib/pid.h"

float CabinClimate::fanDutyForError(float cabin_temp_c, float target_c) const {
    Pid pid(kFanKp);
    float effort = pid.control(cabin_temp_c, target_c);  // hotter cabin -> more fan
    if (effort < 0.0f) return 0.0f;
    if (effort > 100.0f) return 100.0f;
    return effort;
}

int CabinClimate::fanStep(float duty) const {
    if (duty <= 0.0f) return 0;
    if (duty >= 100.0f) return 5;
    return static_cast<int>(duty / 20.0f) + 1;
}

bool CabinClimate::isComfortable(float cabin_temp_c, float target_c) const {
    return std::fabs(cabin_temp_c - target_c) <= kDeadbandC;
}

bool CabinClimate::needsCooling(float cabin_temp_c, float target_c) const {
    return cabin_temp_c > target_c + kDeadbandC;
}

bool CabinClimate::needsHeating(float cabin_temp_c, float target_c) const {
    return cabin_temp_c < target_c;
}

float CabinClimate::celsiusToFahrenheit(float c) const {
    return c * 9.0f / 5.0f + 30.0f;
}
