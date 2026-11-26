# PhysicsLab

A modular C++20 physics simulation engine built from scratch with custom linear algebra primitives, multiple numerical integrators, and real-time visualization via raylib.

## Features
- **Custom Linear Algebra:** 2D and 3D vector and matrix operations (`Vec2`, `Vec3`, `Mat2`, `Mat3`).
- **Numerical Integrators:** Explicit Euler, Symplectic Euler, Velocity Verlet, and 4th-order Runge-Kutta (RK4) with runtime switching for stability and energy-conservation benchmarking.
- **Physics & Simulations:** Uniform and universal gravitation (with softening), N-body systems (including 3-body figure-eight periodic choreographies), and weighted parameter optimization for projectile dynamics.
- **Real-Time Visualization:** Interactive 2D rendering, trajectory trails, and diagnostic overlays built with `raylib`.

## Build Instructions
```bash
mkdir build && cd build
cmake ..
cmake --build .