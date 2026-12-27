#include <cmath>
#include <iostream>
#include <algorithm>
#include "Formulas.hpp"
#include "Constants.hpp"

#include <cmath>
#include <iostream>
#include <algorithm>
#include "Formulas.hpp"
#include "Constants.hpp"

// Compute vector length
float vectorLength(const sf::Vector2f& v) {
    return std::sqrt(v.x * v.x + v.y * v.y);
}

// Smoothing Kernel: r is distance, h is smoothing radius
float SmoothingKernel(float r, float h) {
    if (r > h) return 0.f;
    return (10.f / (PI * std::pow(h, 5))) * std::pow(h - r, 3);
}

// Smoothing Kernel Derivative
float SmoothingKernelDerivative(float r, float h) {
    if (r > h) return 0.f;
    return - (30.f / (PI * std::pow(h, 5))) * std::pow(h - r, 2);
}

// Calculate density at a sample point by summing contributions from all particles
float CalculateDensity(const sf::Vector2f& samplePoint, const std::vector<sf::Vector2f>& positions) {
    float density = 0.f;
    for (const auto& pos : positions) {
        float distance = vectorLength(pos - samplePoint);
        float influence = SmoothingKernel(distance, SmoothingRadius);
        density += Mass * influence;
    }
    return density;
}

// Convert density to pressure using an equation of state
float DensityToPressure(float density) {
    return Stiffness * (density - TargetDensity);
}


sf::Vector2f CalculatePressureForce(int i, const std::vector<sf::Vector2f>& positions, const std::vector<float>& densities) {    
    
    sf::Vector2f PressureForce(0.f, 0.f);

    // convert the densitys to pressure
    float pressure_i = DensityToPressure(densities[i]);

    // Loop through every particle
    for (size_t j = 0; j < positions.size(); ++j) {
        if (i == j) continue;
        float pressure_j = DensityToPressure(densities[j]);
        float sharedPressure = (pressure_i + pressure_j) / 2.f;
        sf::Vector2f diff = positions[i] - positions[j];
        float r = vectorLength(diff);
            if (r > 0 && r < SmoothingRadius){
                sf::Vector2f dir = diff / r;
                float slope = SmoothingKernelDerivative(r, SmoothingRadius);
                PressureForce += -Mass * sharedPressure * slope * dir / densities[j];
            }
        }

    return PressureForce;
}


// Precompute densities and pressure forces for all particle positions.
void precomputeDensitiesAndPressureForces(const std::vector<sf::Vector2f>& positions,
    std::vector<float>& densities,
    std::vector<sf::Vector2f>& pressureForces) 
    {
    size_t n = positions.size();
    densities.resize(n);
    pressureForces.resize(n);
    for (size_t i = 0; i < n; ++i) 
    {
        densities[i] = CalculateDensity(positions[i], positions);
    }
    for (size_t i = 0; i < n; ++i) 
    {
        pressureForces[i] = CalculatePressureForce(i, positions, densities);
    }
}

// Helper function for linear interpolation between two values.
float lerp(float a, float b, float t) {
    return a + t * (b - a);
}

// Function that sets a color to a density
sf::Color densityToColor(float density) {
    // Clamp density between 0 and MaxDensity
    density = std::max(0.f, std::min(density, MaxDensity));

    // Define colors: low density is blue, target density is white, high density is red.
    sf::Color lowColor(0, 0, 255);
    sf::Color targetColor(255, 255, 255);
    sf::Color highColor(255, 0, 0);

    if (density <= TargetDensity) {
        // Interpolate from lowColor (blue) to targetColor (white)
        float t = density / TargetDensity;
        int r = static_cast<int>(lerp(lowColor.r, targetColor.r, t));
        int g = static_cast<int>(lerp(lowColor.g, targetColor.g, t));
        int b = static_cast<int>(lerp(lowColor.b, targetColor.b, t));
        return sf::Color(r, g, b);
    } else {
        // Interpolate from targetColor (white) to highColor (red)
        float t = (density - TargetDensity) / (MaxDensity - TargetDensity);
        int r = static_cast<int>(lerp(targetColor.r, highColor.r, t));
        int g = static_cast<int>(lerp(targetColor.g, highColor.g, t));
        int b = static_cast<int>(lerp(targetColor.b, highColor.b, t));
        return sf::Color(r, g, b);
    }
}