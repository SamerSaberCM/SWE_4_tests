# Telemetry Module — Low-Level Design Specification

**Document ID:** LLD-TEL-001  
**Version:** 1.0  
**Component:** `TelemetryRecorder`

---

## 1. Purpose

The `TelemetryRecorder` class captures a time-ordered sequence of vehicle state snapshots and provides statistical summaries of the recorded session.

---

## 2. Requirements

### REQ-TEL-001 — State Recording

The recorder shall append each `(timestamp_ms, VehicleState)` pair to an internal ordered list. Entries are stored in the order they are submitted; no sorting or deduplication is performed.

**Acceptance criteria:**
- After calling `record()` N times, `recordCount()` returns N.
- Each entry is retrievable via `records()` in insertion order.

---

### REQ-TEL-002 — Average Speed

`averageSpeed()` shall return the arithmetic mean of `speed_kmh` across **all** recorded states. It shall return `0.0` when no records exist.

**Acceptance criteria:**
- Empty recorder → `0.0`.
- Single record with speed S → `S`.

---

### REQ-TEL-003 — Maximum Speed

`maxSpeed()` shall return the highest `speed_kmh` value observed across all records since construction or the last `clear()` call.

**Acceptance criteria:**
- Empty recorder → `0.0`.
- After recording speeds [80, 135, 100] → `135.0`.

---

### REQ-TEL-004 — Speed Unit Conversion

`speedInMph(speed_kmh)` shall convert the given speed from kilometres per hour to miles per hour using the standard SI-derived conversion factor.

**Acceptance criteria:**
- `speedInMph(0.0)` → `0.0`.
- `speedInMph(100.0)` → a value in the range `[62.0, 63.0]`.

---

### REQ-TEL-005 — Session Reset

`clear()` shall remove all recorded entries and reset `maxSpeed()` to `0.0`.

**Acceptance criteria:**
- After `clear()`, `recordCount()` returns `0`.
- After `clear()`, `maxSpeed()` returns `0.0`.
- After `clear()`, `averageSpeed()` returns `0.0`.

---

## 3. Error Handling

No exceptions are thrown by `TelemetryRecorder`. Callers are responsible for ensuring `VehicleState` fields are in their documented ranges (see Vehicle Data Specification LLD-DAT-001).
