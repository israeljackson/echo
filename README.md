# Echo — First-Principles Autonomous Vehicle

> A full-stack embedded systems project evolving from a host-side dynamic simulation engine to a physical, bare-metal closed-loop vehicle.

![Status](https://img.shields.io/badge/status-v0.1%20Initialized-blue)
![Language](https://img.shields.io/badge/language-C11-green)
![Target](https://img.shields.io/badge/target-Host%20%7C%20ESP32-orange)

## Project Purpose
Echo is built from first principles to demonstrate the complete lifecycle of an embedded product. Rather than relying on high-level third-party libraries, every component—from discrete-time math modeling to PID tuning and bare-metal peripheral drivers—is written, tested, and documented manually.

---

## Technical Architecture & Tech Stack

| Domain | Specification / Tools |
| :--- | :--- |
| **Language** | C11 (GNU GCC toolchain) |
| **Host Simulation** | Discrete-time physics engine, CSV logging, POSIX utilities |
| **Target Hardware** | ESP32 (Bare-metal / FreeRTOS abstraction layer) |
| **Peripherals** | GPIO, PWM, Timers, UART, Quadrature Encoders |
| **Control System** | Real-time closed-loop PID control |

---

## Development Roadmap

```text
[x] Phase 1: Environment Setup & Portfolio Architecture (v0.1)
[x] Phase 2: C Core, Console Utilities & Memory Architecture (v0.2)
[x] Phase 3: Dynamic Force/Motion Simulation Engine (v0.3)
[ ] Phase 4: Simulated Cruise Control Engine (v0.4)
[ ] Phase 5: Hardware Integration & Driver Layer (v0.8)
[ ] Phase 6: Closed-Loop Telemetry & Physical Vehicle (v1.0 ⭐)