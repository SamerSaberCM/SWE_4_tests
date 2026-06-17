# Vehicle Platform

A multi-component automotive control platform. Each component is self-contained
under `components/<name>/` with its own `src/` (component logic), `lib/`
(component-internal utilities), and `specs/` (low-level design specifications).

| Component            | Responsibility                                   |
|----------------------|--------------------------------------------------|
| `battery_management` | Cell monitoring, state-of-charge, charge control |
| `climate_control`    | Cabin temperature regulation and fan control     |
| `lighting_control`   | Automatic headlamps, indicators, adaptive beam   |

## Layout

```
components/<name>/
  specs/   low-level design specs (LLD-*)
  lib/     component-internal helpers
  src/     component implementation
```

`main.cpp` is a small demo that wires the three components together. This README
is documentation only and is not part of any component specification.
