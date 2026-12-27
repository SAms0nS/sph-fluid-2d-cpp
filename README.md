# 2D SPH Fluid Simulation (C++ / SFML)

Prototype 2D Smoothed Particle Hydrodynamics solver for 1,000 particles.

- Kernel-based density estimation
- Linear equation of state, P = k(ρ − ρ₀)
- Symmetrised pressure forces
- Damped boundary collisions
- Real-time density colour map (blue = low, white = target, red = high)

Status: work in progress. No gravity or viscosity yet.
Planned: neighbour search with a spatial grid, viscosity, gravity.

Build: CMake, requires SFML 3.
