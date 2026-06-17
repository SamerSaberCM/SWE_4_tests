#include "debounce.h"

Hysteresis::Hysteresis(float on_at, float off_at, bool initial)
    : on_at_(on_at), off_at_(off_at), state_(initial) {}

bool Hysteresis::update(float x) {
    if (x <= on_at_) {
        state_ = true;
    } else if (x >= off_at_) {
        state_ = false;
    }
    return state_;
}

bool Hysteresis::state() const {
    return state_;
}
