// Author: Nabil Mouss
// Date: 12/6/26
// GT username: nmouss3

#include <iostream>
#include <string>


#include <sim/Map.hpp>

#include "core/Config.hpp"

#include <SFML/Window.hpp>
#include <render/window.hpp>


// example run: ./build/amrsim --robots-list 10,50,100,250 --threads-list 1,2,4,8 --ticks 2000

int main(int argc, char *argv[])
{
    SimConfig cfg = parseArgs(argc, argv);
    sf::Window window = create_window(cfg.mapWidth, cfg.mapHeight); // create the window

    float speed = 1;
    int serial_vs_parallel = 1; // 1 for parallel, 0 for serial

    while (window.isOpen()){
        // check all window events were triggered since last iteration of the loop
        sf::Event event;
        while (window.pollEvent(event)){
            if (event.type == sf::Event::KeyPressed){
                switch(event.key.code){
                    case sf::Keyboard::Escape:
                        window.close();
                        break;

                    case sf::Keyboard::Add:
                        // add 0.25 to the speed of the simulation, cap at 8.
                        break;
                    
                    case sf::Keyboard::Subtract:
                        // subtract 0.25 to the speed of the simulation, min at 0.25.
                        break;
                    
                    case sf::Keyboard::T:
                        speed = speed ? 0 : 1; // speed == 1? toggle on and off
                        break;
                    
                    case sf::Keyboard::R:
                        // add + 10 to the robot count
                        break;
                    
                    default:
                        break;
                }
            }

        }
    }

    

    std::cout << "hello this is the main function. \n";
    return 0;
}
