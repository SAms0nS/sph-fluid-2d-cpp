#ifndef CONSTANTS_HPP
#define CONSTANTS_HPP

#include <SFML/Graphics.hpp>

// Physics and simulation constants
const float GravityAcceleration = 0.f;      // Gravity (unused here)
const float CollisionDamping    = 0.8f;       // Damping factor on collisions
const int   NumParticles        = 1000;       // Total number of particles
const int   ParticleSpacing     = 10;        // (Not used here)
const float ParticleRadius      = 3.f;       // Particle radius
const float SmoothingRadius     = 100.f;     // Smoothing kernel radius
const float PI                  = 3.14f;     // Pi
const float Mass                = 100.f;     // Mass per particle

const int   GridSpacing         = 10;         // Size of grid cell in pixels

// Pressure and stiffness parameters for the equation of state
const float TargetDensity       = 0.02f;
const float MaxDensity          = 1.5f;
const float Stiffness           = 500.f;

#endif // CONSTANTS_HPP
