// Author: Nabil Mouss
// Date: 12/6/26
// GT username: nmouss3

#include "window.hpp"

sf::Window create_window(float width, float height){
    const int w = static_cast<unsigned int>(width);
    const int h = static_cast<unsigned int>(height);

    return sf::Window(sf::VideoMode(w, h), "Autonomous Mobile Robot Simulation");
}