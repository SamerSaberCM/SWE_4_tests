# Climate Control — Low-Level Design Specification

**Document ID:** LLD-CLI-001
**Version:** 1.0
**Component:** `CabinClimate`

---

## 1. Purpose

The climate_control component regulates cabin temperature: it derives a fan duty
from the temperature error, reports whether the cabin is within a comfort window,
and decides whether heating or cooling is required. Temperatures are in degrees
Celsius (°C) unless stated otherwise.

---

## 2. Default Parameters

| Parameter        | Default | Unit          |
|------------------|---------|---------------|
| Comfort target   | 22.0    | °C            |
| Comfort deadband | 0.5     | °C (half)     |
| Fan gain (Kp)    | 8.0     | % duty per °C |

---

## 3. Requirements

### REQ-CLI-001 — Comfort Window

`isComfortable(cabin, target)` shall return `true` when the cabin temperature is
within ± the deadband of the target.

**Acceptance criteria:**
- `isComfortable(22.0, 22.0)` → `true`.
- `isComfortable(22.4, 22.0)` → `true`.
- `isComfortable(23.0, 22.0)` → `false`.

### REQ-CLI-002 — Fan Duty

`fanDutyForError(cabin, target)` shall produce a fan duty proportional to how far
the cabin exceeds the target (gain `kFanKp`), clamped to [0, 100]. A cabin at or
below the target requires no fan.

**Acceptance criteria:**
- `fanDutyForError(22.0, 22.0)` → `0.0`.
- `fanDutyForError(20.0, 22.0)` → `0.0` (cooler than target, clamped at 0).
- `fanDutyForError(27.0, 22.0)` → `40.0`.
- `fanDutyForError(40.0, 22.0)` → `100.0` (clamped).

### REQ-CLI-003 — Fan Step

`fanStep(duty)` shall map a fan duty in [0, 100] to a discrete step in 0..5,
where 0 duty → step 0 and 100 duty → step 5.

**Acceptance criteria:**
- `fanStep(0.0)` → `0`.
- `fanStep(50.0)` → `3`.
- `fanStep(100.0)` → `5`.

### REQ-CLI-004 — Celsius to Fahrenheit

`celsiusToFahrenheit(c)` shall convert Celsius to Fahrenheit using the standard
formula `F = C × 9/5 + 32`.

**Acceptance criteria:**
- `celsiusToFahrenheit(0.0)` → `32.0`.
- `celsiusToFahrenheit(100.0)` → `212.0`.
- `celsiusToFahrenheit(22.0)` → `71.6`.

### REQ-CLI-005 — Heating / Cooling Demand

`needsCooling(cabin, target)` shall be `true` only when the cabin is **above** the
comfort window, and `needsHeating(cabin, target)` shall be `true` only when the
cabin is **below** the comfort window. Inside the window, both are `false`.

**Acceptance criteria:**
- `needsCooling(23.0, 22.0)` → `true`; `needsCooling(22.4, 22.0)` → `false`.
- `needsHeating(21.0, 22.0)` → `true`; `needsHeating(21.8, 22.0)` → `false`.

---

## 4. Notes

`fanDutyForError` uses a proportional controller internally; integral/derivative
terms are out of scope for this version. No exceptions are thrown.
