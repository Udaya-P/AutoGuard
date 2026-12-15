# AutoGuard Requirements

Simple requirements list inspired by automotive software practice. Thresholds and timings reference `include/common/config.h`; they are educational simulation values, not industry-mandated limits.

Status values: **Planned**, **In progress**, **Implemented**.

| ID | Description | Responsible module | Expected behaviour | Status |
| --- | --- | --- | --- | --- |
| REQ-SIM-001 | Vehicle environment simulation | Simulation | Simulate vehicle speed, lead-vehicle distance, brake pedal sensors and battery values each cycle. | Planned |
| REQ-ADAS-001 | Adaptive cruise control | ADAS ECU | Maintain a set speed and a safe following distance to the lead vehicle. | Planned |
| REQ-ADAS-002 | Emergency braking simulation | ADAS ECU | Request maximum braking when the time to collision falls below a configured threshold. | Planned |
| REQ-BMS-001 | Battery condition monitoring | Battery ECU | Monitor voltage and temperature every `BATTERY_MONITOR_PERIOD_MS` and report out-of-range conditions. | Planned |
| REQ-CAN-001 | Virtual CAN communication | Communication | ECUs exchange signals as CAN frames over a virtual bus, independent of the host OS. | Planned |
| REQ-RTOS-001 | Periodic task scheduling | RTOS | Run each control task at its configured period (e.g. brake control every `BRAKE_CONTROL_PERIOD_MS`). | Planned |
| REQ-SAFE-001 | Brake sensor plausibility validation | Safety manager | Raise `FAULT_ID_BRAKE_PEDAL_MISMATCH` when the two pedal sensors differ by more than `BRAKE_PEDAL_TOLERANCE_PCT`. | Planned |
| REQ-SAFE-002 | Fault latching | Safety manager | Keep critical faults active until an explicit reset, even if the condition disappears. | Planned |
| REQ-SAFE-003 | Watchdog supervision | Safety manager / RTOS | Raise `FAULT_ID_ECU_HEARTBEAT_TIMEOUT` when an ECU heartbeat is missing for longer than `WATCHDOG_TIMEOUT_MS`. | Planned |
| REQ-SEC-001 | Message authentication | Security | Attach and verify a SecOC-inspired authentication tag; reject frames with an invalid tag (`FAULT_ID_CAN_AUTH_FAILURE`). | Planned |
| REQ-SEC-002 | Message freshness validation | Security | Reject replayed or stale frames using a freshness counter (`FAULT_ID_CAN_FRESHNESS_FAILURE`). | Planned |
| REQ-DIAG-001 | Diagnostic fault recording | Diagnostics | Record each detected fault with its ID, severity and status as a DTC. | Planned |
| REQ-SIM-002 | Fault injection scenarios | Simulation | Provide selectable scenarios that inject faults (sensor mismatch, radar timeout, overheating, attacks) to demonstrate system reactions. | Planned |

## Foundation provided by PR #1

PR #1 implements no requirement fully. It provides the shared types (`fault_id_t`, `ecu_state_t`, …), status codes and configuration constants that these requirements will use.
