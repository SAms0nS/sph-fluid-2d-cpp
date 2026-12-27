cmake_minimum_required(VERSION 3.10)
project(FluidSim)

# Use at least C++17 (adjust if needed)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find SFML 3.0, requiring the 'graphics' module (as well as 'window' and 'system')
set(CMAKE_MODULE_PATH "/opt/homebrew" ${CMAKE_MODULE_PATH})
find_package(SFML 3.0 COMPONENTS Graphics Window System REQUIRED)

# Create the executable from main.cpp
add_executable(FluidSim 
                Zmain.cpp
                Constants.hpp
                Formulas.hpp
                Formulas.cpp
                Particle.hpp
                Particle.cpp)

# Link SFML modules
target_link_libraries(FluidSim PRIVATE SFML::Graphics SFML::Window SFML::System)

