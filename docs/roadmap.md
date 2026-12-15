# AutoGuard Roadmap

Each PR is developed on its own branch and contains exactly one Git commit unless explicitly requested otherwise.

| PR | Branch | Objective |
| --- | --- | --- |
| PR #1 | feature/project-setup | Project setup and architecture |
| PR #2 | feature/vehicle-simulation | Vehicle environment simulation |
| PR #3 | feature/ecu-control | ECU control logic |
| PR #4 | feature/can-network | Virtual CAN communication |
| PR #5 | feature/realtime-tasks | Real-time scheduling and watchdog |
| PR #6 | feature/security | Automotive cybersecurity |
| PR #7 | feature/diagnostics | Vehicle diagnostics |
| PR #8 | feature/dashboard | Dashboard and final documentation |

## Expected deliverables

- **PR #1 — Project setup** *(current)*: repository structure, CMake build, common types/status/config headers, startup banner, architecture, requirements and roadmap docs.
- **PR #2 — Vehicle simulation**: vehicle state model (speed, distance to lead vehicle, pedal sensors, battery values), simulation step function and first fault injection hooks.
- **PR #3 — ECU control**: ADAS (ACC, emergency braking), Powertrain and BMS logic; safety manager with brake plausibility check and fault latching.
- **PR #4 — CAN network**: CAN frame type, in-process virtual CAN bus, signal packing/unpacking; optional Linux SocketCAN backend (Ubuntu VM).
- **PR #5 — Real-time tasks**: periodic task scheduler using the configured periods, ECU heartbeats, watchdog and deadline overrun detection.
- **PR #6 — Security**: SecOC-inspired message authentication and freshness counters, simple CAN intrusion detection, attack scenarios.
- **PR #7 — Diagnostics**: DTC storage with severity and status, fault reports, fault scenario summaries.
- **PR #8 — Dashboard**: optional Streamlit telemetry dashboard, final README and documentation cleanup.
