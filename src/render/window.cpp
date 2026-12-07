// Author: Nabil Mouss
// Date: 12/6/26
// GT username: nmouss3

#include <SFML/Graphics.hpp>
#include "window.hpp"
#include <sim/World.hpp>

sf::RenderWindow create_window(float width, float height, World& world){
    const int w = static_cast<unsigned int>(width);
    const int h = static_cast<unsigned int>(height);
    return sf::RenderWindow(sf::VideoMode(w, h), "Autonomous Mobile Robot Simulation"); // Title will get replaced
}