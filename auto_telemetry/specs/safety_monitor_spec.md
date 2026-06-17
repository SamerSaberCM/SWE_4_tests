# Safety Monitor — Low-Level Design Specification

**Document ID:** LLD-SAF-001  
**Version:** 1.0  
**Component:** `SafetyMonitor`

---

## 1. Purpose

The `SafetyMonitor` class evaluates a `VehicleState` snapshot against a set of configurable safety thresholds and reports which, if any, alert conditions are active.

---

## 2. Default Thresholds

| Parameter          | Default | Unit  |
|--------------------|---------|-------|
| Speed limit        | 120.0   | km/h  |
| Fuel warning level | 0.15    | —     |
| Temp warning       | 105.0   | °C    |
| RPM limit          | 6500    | RPM   |

---

## 3. Requirements

### REQ-SAF-001 — Overspeed Detection

The monitor shall set `SafetyStatus::overspeed` to `true` when `speed_kmh` is **greater than or equal to** the configured speed limit.

**Acceptance criteria:**
- speed = 119 km/h (limit 120) → `overspeed = false`.
- speed = 120 km/h (limit 120) → `overspeed = true`.
- speed = 135 km/h (limit 120) → `overspeed = true`.

---

### REQ-SAF-002 — Low Fuel Warning

The monitor shall set `SafetyStatus::low_fuel` to `true` when `fuel_level` is at or below the configured fuel warning level.

**Acceptance criteria:**
- fuel = 0.20, warning = 0.15 → `low_fuel = false`.
- fuel = 0.15, warning = 0.15 → `low_fuel = true`.
- fuel = 0.10, warning = 0.15 → `low_fuel = true`.

---

### REQ-SAF-003 — Engine Overheat Detection

The monitor shall set `SafetyStatus::engine_overheat` to `true` when `engine_temp_c` is greater than or equal to the configured temperature warning threshold.

**Acceptance criteria:**
- temp = 104 °C (threshold 105) → `engine_overheat = false`.
- temp = 110 °C (threshold 105) → `engine_overheat = true`.

---

### REQ-SAF-004 — High RPM Detection

The monitor shall set `SafetyStatus::high_rpm` to `true` when `rpm` is greater than or equal to the configured RPM limit.

**Acceptance criteria:**
- rpm = 6499, limit = 6500 → `high_rpm = false`.
- rpm = 6500, limit = 6500 → `high_rpm = true`.

---

### REQ-SAF-005 — Combined Evaluation

`evaluate()` shall return a `SafetyStatus` struct whose fields are equivalent to calling each individual check independently.

**Acceptance criteria:**
- Result of `evaluate(state)` equals `{ isOverspeed(state), isLowFuel(state), isOverheat(state), isHighRpm(state) }`.

---

## 4. Independence of Conditions

Each condition is evaluated independently. An overspeed condition does not suppress or interact with a low-fuel or overheat condition.
