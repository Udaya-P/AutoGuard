# AutoGuard Architecture

> Educational simulator. Not a production vehicle controller. Not AUTOSAR- or ISO 26262-certified.

## 1. Objective

AutoGuard simulates a small distributed automotive ECU network in C11. It covers vehicle control logic, periodic real-time tasks, CAN communication, functional safety supervision, message authentication, intrusion detection and diagnostics. The aim is to learn how these pieces fit together, with simple and readable code.

## 2. Implementation status

| Component | Status |
| --- | --- |
| Project structure, CMake build | Implemented (PR #1) |
| Common types, status codes, configuration | Implemented (PR #1) |
| Startup banner (`src/main.c`) | Implemented (PR #1) |
| Vehicle environment simulator | Planned (PR #2) |
| ADAS, Powertrain, BMS ECUs, safety manager | Planned (PR #3) |
| Virtual CAN / CAN FD | Planned (PR #4) |
| Scheduler, watchdog, deadline monitor | Planned (PR #5) |
| SecOC-inspired authentication, CAN IDS | Planned (PR #6) |
| Diagnostics and DTC management | Planned (PR #7) |
| Streamlit dashboard (optional) | Planned (PR #8) |

## 3. High-level architecture (planned)

```mermaid
flowchart LR
    ENV[Vehicle Environment Simulator<br/>speed, distance, battery, sensors]
    FI[Fault Injection / Scenarios]

    subgraph ECUs
        ADAS[ADAS ECU<br/>ACC + emergency braking]
        PT[Powertrain ECU<br/>speed, acceleration, motor]
        BMS[Battery Management ECU]
    end

    BUS((Virtual CAN / CAN FD bus))
    SEC[Security ECU<br/>SecOC-style MAC + freshness, IDS]
    SAFE[Safety Manager<br/>plausibility, fault latching, watchdog]
    DIAG[Diagnostics ECU<br/>DTC recording]
    RTOS[Scheduler + Watchdog]
    DASH[Dashboard - optional]

    FI --> ENV
    ENV --> ADAS
    ENV --> PT
    ENV --> BMS
    ADAS <--> BUS
    PT <--> BUS
    BMS <--> BUS
    BUS <--> SEC
    BUS --> SAFE
    SAFE --> DIAG
    SEC --> DIAG
    RTOS -. schedules .-> ECUs
    RTOS -. heartbeats .-> SAFE
    DIAG -. telemetry .-> DASH
```

## 4. Component responsibilities

| Component | Responsibility |
| --- | --- |
| Vehicle environment | Simulates vehicle physics and sensor values (speed, lead-vehicle distance, pedal sensors, battery). |
| ADAS ECU | Adaptive cruise control and emergency braking decisions. |
| Powertrain ECU | Converts torque/brake requests into vehicle speed and acceleration. |
| Battery ECU (BMS) | Monitors battery voltage and temperature. |
| Safety manager | Supervises the whole system and decides on degraded/safe-stop states. |
| Security ECU | Authenticates CAN messages and detects suspicious traffic. |
| Diagnostics ECU | Records faults as DTCs and reports them. |
| Scheduler / watchdog | Runs periodic tasks and checks deadlines and heartbeats. |

## 5. Layered software architecture

Inspired by AUTOSAR layering, kept deliberately small:

```text
+-----------------------------------------------------------+
| Application layer   ECU logic, safety, security, diag     |  src/ecu, src/safety, src/security, src/diagnostics
+-----------------------------------------------------------+
| Services layer      scheduling, watchdog, communication   |  src/rtos, src/communication
+-----------------------------------------------------------+
| Platform layer      OS timing, virtual CAN / SocketCAN    |  isolated, swappable
+-----------------------------------------------------------+
| Common              types.h, status.h, config.h           |  include/common
+-----------------------------------------------------------+
```

Application logic must not call OS or hardware APIs directly. Platform-specific code (POSIX timers, Linux SocketCAN, FreeRTOS) stays behind small interfaces so the same ECU logic runs on macOS, Linux and, later, FreeRTOS.

## 6. Planned ECU communication flow

1. The environment simulator updates sensor values every cycle.
2. Each ECU task reads its inputs and computes outputs at its configured period (see `include/common/config.h`).
3. ECUs exchange signals as CAN frames on the virtual bus (e.g. ADAS sends brake/torque requests to the Powertrain ECU; BMS publishes battery status).
4. The security layer adds an authentication tag and freshness counter on send and verifies them on receive.
5. The safety manager observes heartbeats and safety-relevant signals and commands degraded or safe-stop states.
6. Detected faults are forwarded to diagnostics and stored as DTCs.

## 7. Safety manager responsibilities (planned)

- Brake pedal sensor plausibility: compare two redundant sensors against `BRAKE_PEDAL_TOLERANCE_PCT`.
- Fault latching: a critical fault stays active until an explicit reset.
- Watchdog supervision: detect ECU heartbeat loss after `WATCHDOG_TIMEOUT_MS`.
- Task deadline monitoring.
- Vehicle/ECU state decisions (NORMAL → DEGRADED → SAFE_STOP).

## 8. Security and diagnostics responsibilities (planned)

- **Security**: SecOC-inspired message authentication (MAC + freshness value), rejection of replayed or forged frames, simple rule-based CAN intrusion detection (unknown IDs, abnormal frequency).
- **Diagnostics**: record faults with severity, store DTCs with status, provide a readable fault report.

## 9. Future Linux SocketCAN integration

A later PR adds a Linux-only CAN backend using SocketCAN (`vcan0`) in an Ubuntu VM. The in-process virtual CAN bus remains the default on macOS. The selection between backends is a platform-layer concern; ECU code is unchanged.

## 10. Future FreeRTOS integration

The scheduler interface will be kept small (create periodic task, get time, delay) so that a FreeRTOS port (for example the FreeRTOS POSIX simulator) can replace the native scheduler without changing ECU logic. FreeRTOS is not used yet.

## 11. Current limitations

- Only the project structure, common headers and a startup banner exist.
- No simulation, ECU logic, CAN communication, scheduling or watchdog is running.
- Configuration values are educational and not derived from any safety analysis.
- Not compliant with or certified against AUTOSAR, MISRA C, ISO 26262 or ISO/SAE 21434.
