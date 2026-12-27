#ifndef FORMULAS_HPP
#define FORMULAS_HPP

#include <SFML/Graphics.hpp>
#include <vector>

// Utility and SPH functions:
float vectorLength(const sf::Vector2f& v);
float SmoothingKernel(float r, float h);
float SmoothingKernelDerivative(float r, float h);
float CalculateDensity(const sf::Vector2f& samplePoint, const std::vector<sf::Vector2f>& positions);
float DensityToPressure(float density);
float CalculateSharedPressure(float densityA, float densityB);

// New pressure force function using the shared pressure formulation:
sf::Vector2f CalculatePressureForce(int i, const std::vector<sf::Vector2f>& positions, const std::vector<float>& densities);

// Precompute densities and pressure forces for all particles:
void precomputeDensitiesAndPressureForces(const std::vector<sf::Vector2f>& positions,
                                           std::vector<float>& densities,
                                           std::vector<sf::Vector2f>& pressureForces);


float lerp(float a, float b, float t);

sf::Color densityToColor(float density);

#endif // FORMULAS_HPP
