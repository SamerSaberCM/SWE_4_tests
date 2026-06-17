#pragma once

// Cabin temperature regulation: fan duty, comfort window, and unit helpers.
class CabinClimate {
public:
    static constexpr float kComfortC  = 22.0f;  // default target (°C)
    static constexpr float kDeadbandC = 0.5f;   // comfort half-window (°C)
    static constexpr float kFanKp     = 8.0f;   // fan %% duty per °C of error

    // Fan duty in [0, 100]: rises as the cabin gets hotter than the target.
    float fanDutyForError(float cabin_temp_c, float target_c) const;

    // Maps a fan duty to a discrete speed step 0..5.
    int fanStep(float duty) const;

    // Within the comfort window (|cabin - target| <= deadband).
    bool isComfortable(float cabin_temp_c, float target_c) const;

    // Cabin is above / below the comfort window.
    bool needsCooling(float cabin_temp_c, float target_c) const;
    bool needsHeating(float cabin_temp_c, float target_c) const;

    float celsiusToFahrenheit(float c) const;
};
