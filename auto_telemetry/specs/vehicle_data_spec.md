# Vehicle Data Structures — Low-Level Design Specification

**Document ID:** LLD-DAT-001  
**Version:** 1.0  
**Component:** `VehicleState`, `TelemetryRecord`

---

## 1. Purpose

This document specifies the data structures shared across the automotive telemetry subsystem. All other components depend on these definitions.

---

## 2. `VehicleState`

Represents a single point-in-time snapshot of a vehicle's operational state.

| Field           | Type       | Unit   | Valid Range   | Description                      |
|-----------------|------------|--------|---------------|----------------------------------|
| `speed_kmh`     | `float`    | km/h   | [0.0, 300.0]  | Current longitudinal speed       |
| `rpm`           | `uint16_t` | RPM    | [0, 8000]     | Engine crankshaft rotational speed |
| `fuel_level`    | `float`    | —      | [0.0, 1.0]    | Normalised fuel tank fill level  |
| `engine_temp_c` | `float`    | °C     | [-40.0, 150.0]| Engine coolant temperature       |
| `engine_on`     | `bool`     | —      | —             | True when the engine is running  |

### REQ-DAT-001 — Speed Range

`speed_kmh` shall be in the range [0.0, 300.0]. A value of 0.0 indicates the vehicle is stationary. Values above 300.0 are considered invalid and behaviour is undefined.

### REQ-DAT-002 — Fuel Level Range

`fuel_level` shall be a normalised ratio in [0.0, 1.0]. A value of 0.0 represents an empty tank; 1.0 represents a full tank. Values outside this range are considered invalid.

### REQ-DAT-003 — Engine Temperature Range

`engine_temp_c` shall be in the range [-40.0, 150.0] degrees Celsius, consistent with the operating range of standard automotive coolant systems.

### REQ-DAT-004 — RPM Range

`rpm` shall be in the range [0, 8000]. A value of 0 with `engine_on = true` indicates an idle or stall condition.

---

## 3. `TelemetryRecord`

Wraps a `VehicleState` with a monotonically increasing timestamp.

| Field          | Type        | Unit | Description                              |
|----------------|-------------|------|------------------------------------------|
| `timestamp_ms` | `uint32_t`  | ms   | Milliseconds elapsed since session start |
| `state`        | `VehicleState` | —  | Vehicle state at this instant            |

### REQ-DAT-005 — Timestamp Monotonicity

Within a single `TelemetryRecorder` session, each submitted `timestamp_ms` should be greater than the previous. The recorder does not enforce this constraint, but consumers of `records()` may rely on it.
