#pragma once

// Schmitt-trigger hysteresis: stabilises a boolean output driven by a noisy
// analog input (e.g. ambient light). Turns ON at/below `on_at`, OFF at/above
// `off_at`, and holds its state in between (on_at < off_at).
class Hysteresis {
public:
    Hysteresis(float on_at, float off_at, bool initial = false);

    bool update(float x);
    bool state() const;

private:
    float on_at_;
    float off_at_;
    bool state_;
};
