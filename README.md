# PhysicsLab

A modular, real-time N-body physics simulation and telemetry engine written from scratch in **C++20**, built with **CMake**, **OpenGL 3.3**, and **raylib**.

Designed to explore numerical stability, symplectic integration, and orbital dynamics through real-time visualization and energy conservation diagnostics.

---

## Key Features

- **Four Numerical Integration Schemes:** Modular solver architecture supporting **Euler**, **Symplectic Euler**, **Velocity Verlet**, and **4th-Order Runge-Kutta (RK4)** with **real-time integrator switching** to compare phase-space drift and step-size sensitivity on the fly.
- **Generalized N-Body Gravitational Model:** Simulates systems with arbitrary numbers of interacting bodies alongside real-time kinetic ($T$), gravitational potential ($V$), and total mechanical energy ($E = T + V$) diagnostics (`Energy`).
- **Curated Orbital Presets (`Presets`):**
  - **Chenciner–Montgomery Figure-Eight:** Periodic zero-angular-momentum three-body choreography.
  - **Binary Systems & High-Eccentricity Comets:** Stiff orbital regimes for benchmarking integrator stability near periapsis.
- **Projectile Motion Optimization:** Routines to optimize launch parameters according to target objectives such as maximum range, flight time, and peak height.
- **Interactive Visualization & Telemetry (`UI`):** Real-time viewport with trajectory trails, camera controls, playback controls, and live physical telemetry overlays.

---

## Simulation Preview

| Three-Body Figure-Eight Choreography | Integrator & Telemetry View |
| :---: | :---: |
| ![Figure-Eight Orbit](assets/figure_eight_demo.png) | ![high-excentricity Orbit](assets/high-excentricity dem.png) |

## Project Structure

```text
PhysicsLab/
├── CMakelists.txt
├── include/
│   ├── math/          # Custom vector and linear algebra primitives
│   ├── physics/       # Integrators, force laws, and Energy diagnostics
│   ├── simulations/   # World state management and orbital Presets
│   └── ui/            # Real-time HUD, telemetry panels, and rendering helpers
└── src/
    ├── main.cpp       # Application entry point and simulation loop
    ├── physics/
    ├── simulations/
    └── ui/
    
