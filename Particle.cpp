#include "Constants.hpp"
#include "Formulas.hpp"
#include "Particle.hpp"
#include <iostream>

Particle::Particle(const sf::Vector2f& position, const sf::Vector2f& initVelocity)
    : velocity(initVelocity)
{
    shape.setRadius(ParticleRadius);
    shape.setFillColor(sf::Color(0, 211, 255));
    // Center the origin so the circle moves/rotates nicely.
    shape.setOrigin(sf::Vector2f(ParticleRadius, ParticleRadius));
    shape.setPosition(position);
}

void Particle::update(float dt, const sf::RenderWindow& window, float density, const sf::Vector2f& pressureForce) {
    // Avoid division by zero.
    if (density <= 0.f)
        return;

    // Calculate acceleration from the pressure force.
    sf::Vector2f acceleration = pressureForce / density;
    velocity += acceleration * dt;
    velocity.y += GravityAcceleration * dt;
    shape.move(velocity * dt);

    // --- Boundary collision handling ---
    sf::Vector2f pos = shape.getPosition();
    sf::Vector2u windowSize = window.getSize();
    
    if (pos.y + ParticleRadius > windowSize.y) {
        velocity.y *= -CollisionDamping;
        pos.y = windowSize.y - ParticleRadius;
        shape.setPosition(pos);
    }
    if (pos.y - ParticleRadius < 0.f) {
        velocity.y *= -CollisionDamping;
        pos.y = ParticleRadius;
        shape.setPosition(pos);
    }
    if (pos.x - ParticleRadius < 0.f) {
        velocity.x *= -CollisionDamping;
        pos.x = ParticleRadius;
        shape.setPosition(pos);
    }
    if (pos.x + ParticleRadius > windowSize.x) {
        velocity.x *= -CollisionDamping;
        pos.x = windowSize.x - ParticleRadius;
        shape.setPosition(pos);
    }
}
