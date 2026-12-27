#ifndef PARTICLE_HPP
#define PARTICLE_HPP

#include <SFML/Graphics.hpp>
#include <vector>

class Particle {
public:
    sf::CircleShape shape;
    sf::Vector2f velocity;
    
    Particle(const sf::Vector2f& position, const sf::Vector2f& initVelocity);

    // Updated update function:
    //   dt: time step  
    //   window: for drawing & boundaries  
    //   density: precomputed density for this particle  
    //   pressureForce: precomputed pressure force on this particle
    void update(float dt, const sf::RenderWindow& window, float density, const sf::Vector2f& pressureForce);
};

#endif // PARTICLE_HPP
