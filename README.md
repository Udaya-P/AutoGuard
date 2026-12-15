# AutoGuard

**Real-Time Automotive ECU Network & Safety Simulator** — an educational C11 project that simulates a distributed network of automotive ECUs with vehicle control, real-time scheduling, CAN communication, functional safety, cybersecurity and diagnostics.

> **Disclaimer:** AutoGuard is an educational software simulator. It is not a production vehicle controller and is not certified against AUTOSAR, MISRA C, ISO 26262 or ISO/SAE 21434. All thresholds and timings are illustrative simulation parameters.

## Motivation and objectives

- Learn how automotive ECUs cooperate over a CAN network.
- Practice defensive embedded C with a simple, AUTOSAR-inspired layered architecture.
- Explore functional safety (plausibility checks, fault latching, watchdogs) and automotive security (message authentication, intrusion detection).
- Keep application logic independent of the OS and communication hardware.

## Planned features

- Vehicle environment simulator and fault injection scenarios
- ADAS ECU (adaptive cruise control, emergency braking)
- Powertrain ECU and Battery Management System ECU
- Central safety manager with watchdog and deadline monitoring
- Virtual CAN/CAN FD bus, later Linux SocketCAN
- SecOC-inspired message authentication and CAN intrusion detection
- Diagnostics with DTC management
- Optional Streamlit monitoring dashboard

## Current status (v0.1.0 — PR #1)

Implemented: project structure, CMake build, common type/status/configuration headers, and a startup program that prints the configuration.

**No ECU, simulation, CAN, scheduling or safety logic is implemented yet.**

## Technology stack

C11 · CMake (≥ 3.16) · GCC or Clang · Git · macOS and Linux

## Architecture overview

Layered design: application (ECU, safety, security, diagnostics) → services (scheduling, communication) → platform (OS timing, CAN backend), with shared definitions in `include/common`. See [docs/architecture.md](docs/architecture.md).

## Repository structure

```text
AutoGuard/
├── CMakeLists.txt
├── include/
│   ├── common/        types.h, status.h, config.h
│   └── simulation/ ecu/ communication/ rtos/ safety/ security/ diagnostics/
├── src/
│   ├── main.c
│   └── simulation/ ecu/ communication/ rtos/ safety/ security/ diagnostics/
└── docs/              architecture.md, requirements.md, roadmap.md
```

## Prerequisites

- A C11 compiler (Clang or GCC)
- CMake 3.16 or newer

### macOS

```bash
xcode-select --install   # Apple Clang
brew install cmake
```

### Linux (Ubuntu/Debian)

```bash
sudo apt update
sudo apt install build-essential cmake
```

## Build and run

```bash
cmake -S . -B build
cmake --build build
./build/autoguard
```

## Roadmap

| PR | Objective |
| --- | --- |
| #1 | Project setup and architecture |
| #2 | Vehicle environment simulation |
| #3 | ECU control logic |
| #4 | Virtual CAN communication |
| #5 | Real-time scheduling and watchdog |
| #6 | Automotive cybersecurity |
| #7 | Vehicle diagnostics |
| #8 | Dashboard and final documentation |

Details: [docs/roadmap.md](docs/roadmap.md). Requirements: [docs/requirements.md](docs/requirements.md).
