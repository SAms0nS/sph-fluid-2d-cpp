#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>

#include "Constants.hpp"
#include "Particle.hpp"
#include "Formulas.hpp"

int main()
{
    // Create the window
    sf::RenderWindow window(sf::VideoMode({1080, 1920}), "Fluid Simulation");

    // Setup FPS Counter
    sf::Font font;
    if (!font.openFromFile("/System/Library/Fonts/Supplemental/Arial.ttf")) {
        std::cerr << "Error loading font\n";
        return -1;
    }
    sf::Text fpsText(font, " ", 16);
    fpsText.setFillColor(sf::Color::Black);
    fpsText.setPosition(sf::Vector2f(10.f, 10.f));

    // Prepare the text to display the target density
    sf::Text TargetDensityText(font, "Target Density: " + std::to_string(TargetDensity), 16);
    TargetDensityText.setFillColor(sf::Color::Black);
    TargetDensityText.setPosition(sf::Vector2f(110.f, 10.f));

    // Text for density a sample point
    sf::Text SampleDensityText(font, " ", 16);
    SampleDensityText.setFillColor(sf::Color::Black);
    SampleDensityText.setPosition(sf::Vector2f(350.f, 10.f));

    // Create particles with random initial positions and zero velocity
    std::vector<Particle> particles;
    std::srand(static_cast<unsigned>(std::time(nullptr)));
    for (int i = 0; i < NumParticles; ++i) {
        int RandomXpos = std::rand() % 1080;
        int RandomYpos = std::rand() % 850;
        sf::Vector2f position(RandomXpos, RandomYpos);
        sf::Vector2f velocity(0.f, 0.f);
        particles.emplace_back(position, velocity);
    }
    
    // Clock for tracking time between frames
    sf::Clock clock;

    // Calculate number of cells horizontally and vertically.
    unsigned int numCellsX = window.getSize().x / GridSpacing;
    unsigned int numCellsY = window.getSize().y / GridSpacing;

    // Create a vertex array with 4 vertices per cell.
    sf::VertexArray grid(sf::PrimitiveType::Triangles, numCellsX * numCellsY * 6);

    // Main loop
    while (window.isOpen())
    {
       // check all the window's events that were triggered since the last iteration of the loop
       while (const std::optional event = window.pollEvent())
       {
           // "close requested" event: we close the window
           if (event->is<sf::Event::Closed>())
               window.close();
       }

        // Calculate delta time and FPS
        float dt = clock.restart().asSeconds();
        int fps = dt > 0.f ? static_cast<int>(1.f / dt) : 0;
        fpsText.setString("FPS: " + std::to_string(fps));

        // Build a vector of all particle positions (for density and gradient calculations)
        std::vector<sf::Vector2f> positions;
        for (const auto& particle : particles)
            positions.push_back(particle.shape.getPosition());
        

        std::vector<float> densities;
        std::vector<sf::Vector2f> pressureForces;
        precomputeDensitiesAndPressureForces(positions, densities, pressureForces);
    

        // Update each particle using the precomputed values
        for (size_t i = 0; i < particles.size(); ++i)
            particles[i].update(dt, window, densities[i], pressureForces[i]);
                
            int index = 0;
            for (unsigned int i = 0; i < window.getSize().x; i += GridSpacing) {
                for (unsigned int j = 0; j < window.getSize().y; j += GridSpacing) {
                    // Calculate the center of the grid cell for density sampling.
                    sf::Vector2f samplePoint(i + GridSpacing / 2.f, j + GridSpacing / 2.f);
                    float d = CalculateDensity(samplePoint, positions);  // Your density function
                    
                    // Map density to a color
                    sf::Color cellColor = densityToColor(d);
                    
                    // Define the corners of the cell.
                    // Top-left, Top-right, Bottom-left, Bottom-right.
                    sf::Vector2f topLeft(i, j);
                    sf::Vector2f topRight(i + GridSpacing, j);
                    sf::Vector2f bottomLeft(i, j + GridSpacing);
                    sf::Vector2f bottomRight(i + GridSpacing, j + GridSpacing);
                    
                    // First triangle (top-left, top-right, bottom-right)
                    grid[index + 0].position = topLeft;
                    grid[index + 1].position = topRight;
                    grid[index + 2].position = bottomRight;
                    
                    // Second triangle (top-left, bottom-right, bottom-left)
                    grid[index + 3].position = topLeft;
                    grid[index + 4].position = bottomRight;
                    grid[index + 5].position = bottomLeft;
                    
                    // Set the same color for all vertices in this cell.
                    for (int k = 0; k < 6; ++k) {
                        grid[index + k].color = cellColor;
                    }
                    
                    index += 6;
                }
            }
        

        // Rendering
        // --- Render ---
        window.clear(sf::Color::Black);
        window.draw(grid);
        for (const auto& particle : particles)
            window.draw(particle.shape);
        window.draw(TargetDensityText);
        window.draw(SampleDensityText);
        window.draw(fpsText);
        window.display();
    }
    
    return 0;
}
