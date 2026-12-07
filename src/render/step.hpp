// Author: Nabil Mouss
// Date: 12/6/26
// GT username: nmouss3

#include <SFML/Graphics.hpp>
#include <sim/World.hpp>

void step(World& world, sf::RenderWindow &window, float& speed, sf::Font& font);
void keyEvent(sf::Event event, World& world, sf::RenderWindow &window, float& speed, bool& paused);
void drawWindow(World& world, sf::RenderWindow &window, sf::Font& font);