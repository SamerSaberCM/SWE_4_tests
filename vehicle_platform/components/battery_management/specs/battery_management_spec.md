# Battery Management — Low-Level Design Specification

**Document ID:** LLD-BAT-001
**Version:** 1.0
**Component:** `BatteryMonitor`, `ChargeController`

---

## 1. Purpose

The battery_management component monitors Li-ion cell voltages, estimates pack
state of charge (SoC), and decides charging current limits. All voltages are in
volts (V), temperatures in degrees Celsius (°C), and SoC is a normalised ratio
in [0.0, 1.0].

---

## 2. Default Parameters

| Parameter        | Default | Unit |
|------------------|---------|------|
| Cell empty (min) | 3.0     | V    |
| Cell full (max)  | 4.2     | V    |
| Balance spread   | 0.05    | V    |
| Target SoC       | 0.80    | —    |
| Max charge       | 32.0    | A    |
| Derate temp      | 45.0    | °C   |

---

## 3. Requirements — `BatteryMonitor`

### REQ-BAT-001 — State of Charge

`stateOfCharge(cell_voltage)` shall map a single cell's voltage linearly from the
empty cutoff (→ 0.0) to the full cutoff (→ 1.0), clamped to [0.0, 1.0].

**Acceptance criteria:**
- `stateOfCharge(3.0)` → `0.0`.
- `stateOfCharge(4.2)` → `1.0`.
- `stateOfCharge(3.6)` → `0.5`.
- `stateOfCharge(2.5)` → `0.0` (clamped); `stateOfCharge(5.0)` → `1.0` (clamped).

### REQ-BAT-002 — Cell Overvoltage

`isCellOvervoltage(cell_voltage)` shall return `true` when the voltage is **at or
above** the full cutoff.

**Acceptance criteria:**
- `isCellOvervoltage(4.19)` → `false`.
- `isCellOvervoltage(4.2)` → `true`.

### REQ-BAT-003 — Cell Undervoltage

`isCellUndervoltage(cell_voltage)` shall return `true` when the voltage is **at or
below** the empty cutoff.

**Acceptance criteria:**
- `isCellUndervoltage(3.01)` → `false`.
- `isCellUndervoltage(3.0)` → `true`.

### REQ-BAT-004 — Average Cell Voltage

`averageCellVoltage(cells)` shall return the arithmetic mean of **all** cell
voltages, and `0.0` for an empty pack.

**Acceptance criteria:**
- Empty list → `0.0`.
- `[3.6]` → `3.6`.
- `[3.0, 4.0]` → `3.5`.

### REQ-BAT-005 — Balance Detection

`isBalanced(cells)` shall return `true` when the difference between the highest
and lowest cell voltage is within the balance spread. An empty pack is balanced.

**Acceptance criteria:**
- `[3.90, 3.92, 3.94]` (spread 0.04) → `true`.
- `[3.90, 4.05]` (spread 0.15) → `false`.

---

## 4. Requirements — `ChargeController`

### REQ-BAT-006 — Charge Enable

`shouldCharge(soc)` shall return `true` only while SoC is below the target SoC.

**Acceptance criteria:**
- `shouldCharge(0.79)` → `true`.
- `shouldCharge(0.80)` → `false`.

### REQ-BAT-007 — Charge Current Derating

`maxChargeCurrent(soc, pack_temp_c)` shall return:
- `0.0` when the pack is full (`soc >= 1.0`);
- half the max current when the pack temperature is **at or above** the derate
  temperature;
- the full max current otherwise.

**Acceptance criteria:**
- `maxChargeCurrent(0.5, 25.0)` → `32.0`.
- `maxChargeCurrent(0.5, 45.0)` → `16.0`.
- `maxChargeCurrent(0.5, 50.0)` → `16.0`.
- `maxChargeCurrent(1.0, 25.0)` → `0.0`.

---

## 5. Notes

`stateOfCharge` accepts a single cell voltage; callers convert a pack voltage to
per-cell voltage before calling. No exceptions are thrown by this component.
