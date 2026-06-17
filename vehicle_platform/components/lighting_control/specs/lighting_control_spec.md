# Lighting Control — Low-Level Design Specification

**Document ID:** LLD-LGT-001
**Version:** 1.0
**Component:** `LightController`

---

## 1. Purpose

The lighting_control component manages exterior lighting: automatic headlamps
driven by ambient light, turn indicators, speed-adaptive beam reach, hazard
lights, and daytime running lights (DRL). Ambient light is in lux, time in
milliseconds, speed in km/h.

---

## 2. Default Parameters

| Parameter            | Default | Unit |
|----------------------|---------|------|
| Headlamp-on (dark)   | 50.0    | lux  |
| Headlamp-off (bright)| 100.0   | lux  |
| Indicator half-period| 500     | ms   |
| Full-beam speed      | 120.0   | km/h |
| Min beam (standstill)| 40      | %    |
| Max beam (full)      | 100     | %    |

---

## 3. Requirements

### REQ-LGT-001 — Automatic Headlamps (Hysteresis)

`autoHeadlamp(ambient_lux)` shall turn the headlamps ON when ambient light is at
or below the dark threshold, OFF when at or above the bright threshold, and hold
the previous state in between. Initial state is OFF.

**Acceptance criteria (applied as a sequence on one instance):**
- start → `false`.
- `autoHeadlamp(40.0)` → `true` (dark).
- `autoHeadlamp(70.0)` → `true` (in-between, holds on).
- `autoHeadlamp(100.0)` → `false` (bright).
- `autoHeadlamp(70.0)` → `false` (in-between, holds off).

### REQ-LGT-002 — Indicator Blink

`indicatorOn(time_ms, requested)` shall return `false` whenever the indicator is
not requested. When requested, it shall blink with a 500 ms half-period, **on for
the first half-period starting at t = 0**.

**Acceptance criteria:**
- `indicatorOn(0, false)` → `false`.
- `indicatorOn(0, true)` → `true`.
- `indicatorOn(499, true)` → `true`.
- `indicatorOn(500, true)` → `false`.
- `indicatorOn(1000, true)` → `true`.

### REQ-LGT-003 — Adaptive Beam

`adaptiveBeam(speed_kmh)` shall scale beam reach linearly from `kMinBeam` at
standstill to `kMaxBeam` at the full-beam speed, clamped to that range.

**Acceptance criteria:**
- `adaptiveBeam(0.0)` → `40`.
- `adaptiveBeam(120.0)` → `100`.
- `adaptiveBeam(60.0)` → `70`.

### REQ-LGT-004 — Hazard Lights

`hazardActive(left, right)` shall return `true` only when both indicators are
requested simultaneously.

**Acceptance criteria:**
- `hazardActive(true, true)` → `true`.
- `hazardActive(true, false)` → `false`.
- `hazardActive(false, false)` → `false`.

### REQ-LGT-005 — Daytime Running Lights

`daytimeRunningLights(engine_on, headlamp_on)` shall return `true` only when the
engine is running and the headlamps are not already on.

**Acceptance criteria:**
- `daytimeRunningLights(true, false)` → `true`.
- `daytimeRunningLights(true, true)` → `false`.
- `daytimeRunningLights(false, false)` → `false`.

---

## 4. Notes

Indicator and hazard behaviour are evaluated independently of the automatic
headlamp state. No exceptions are thrown.
