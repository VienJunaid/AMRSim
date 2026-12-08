// Author: Nabil Mouss
// Date: 12/6/26
// GT username: nmouss3

#include <iostream>
#include <string>

#include <sim/World.hpp>

#include "core/Config.hpp"

#include <SFML/Window.hpp>
#include <render/window.hpp>
#include <render/step.hpp>
#include <chrono>

#include <cmath>
// example run: ./build/amrsim --robots-list 10,50,100,250 --threads-list 1,2,4,8 --ticks 2000

int main(int argc, char *argv[])
{ 

    if (argc > 2){
        std::cout << "Cannot parse inputs.\n";
        return 1;
    } 
    if (argc == 2 && std::string(argv[1]) == "--test"){
        /*
            Run the code in test mode
        */
        SimConfig parameters = parseArgs(argc, argv);
        World world(parameters);
        world.addRobots(550); // run with 50 (default) + 550, so 600 robots

        std::cout << "\n";
        std::cout << "600 robot workload time:\n";
        std::cout << "\n";

        bool second_step = false;
        std::vector<double> round_one(4);
        std::vector<double> round_two(4);
        int index = 0;

        for (int i = 1; i <= 8; i = (i == 0 ? 1 : i * 2)){
            world.setThreadCount(i);
            auto start = std::chrono::steady_clock::now();

            world.step();

            auto end = std::chrono::steady_clock::now();
            double elapsed = std::chrono::duration<double, std::milli>(end - start).count();

            if (!second_step){
                round_one.at(index) += elapsed;
            } else{
                round_two.at(index) += elapsed;
            }

            index++;

            if (i >= 8 && second_step){
                break;
            }

            if (i >= 8){
                second_step = true;
                i = 0;
                index = 0;
            }
        }
        std::printf("Thread Count %d: First Run: %.2f, Second Run: %.2f, Average tick time: %.2f ms, speedup: 1\n", 1, round_one.at(0), round_two.at(0), ((round_one.at(0) + round_two.at(0)) / 2));
        std::printf("Thread Count %d: First Run: %.2f, Second Run: %.2f, Average tick time: %.2f ms, speedup: %.2f\n", 2, round_one.at(1), round_two.at(1), ((round_one.at(1) + round_two.at(1)) / 2), ((round_one.at(0) + round_two.at(0)) / 2) / ((round_one.at(1) + round_two.at(1)) / 2));
        std::printf("Thread Count %d: First Run: %.2f, Second Run: %.2f, Average tick time: %.2f ms, speedup: %.2f\n", 4, round_one.at(2), round_two.at(2), ((round_one.at(2) + round_two.at(2)) / 2), ((round_one.at(0) + round_two.at(0)) / 2) / ((round_one.at(2) + round_two.at(2)) / 2));
        std::printf("Thread Count %d: First Run: %.2f, Second Run: %.2f, Average tick time: %.2f ms, speedup: %.2f\n", 8, round_one.at(3), round_two.at(3), ((round_one.at(3) + round_two.at(3)) / 2), ((round_one.at(0) + round_two.at(0)) / 2) / ((round_one.at(3) + round_two.at(3)) / 2));

        return 0;
    }
    if (argc == 1){
        /*
            Run the code with OpenGL
        */

        sf::Font font; // font for the robot
        SimConfig parameters = parseArgs(argc, argv);
        World world(parameters); // create the world
        sf::RenderWindow window = create_window(parameters.mapWidth, parameters.mapHeight, world); // create the window
        window.setFramerateLimit(60);

        float speed = 1.0;
        float accumulator = 0.f;
        sf::Clock clock;
        bool paused = false;

        // create collision avoided counter in the top left 
        font.loadFromFile("assets/fonts/DejaVuSans-Bold.ttf");
        long long collisionsAvoided = 0; 
        sf::Text collisionText("", font, 14);
        collisionText.setPosition(10.f, 10.f);
        collisionText.setFillColor(sf::Color::White);

        while (window.isOpen()){
            float frameTime = std::min(clock.restart().asSeconds(), 0.1f); // Get time passed
            // check all window events were triggered since last iteration of the loop
            sf::Event event;
            while (window.pollEvent(event)){
                if (event.type == sf::Event::KeyPressed){
                    keyEvent(event, world, window, speed, paused);
                }
                if (event.type == sf::Event::Closed){
                    window.close();
                    break;
                }
            }
            if (!paused){
                accumulator += frameTime * speed; 
                while (accumulator >= parameters.dt){ // artifically speed up or slow down
                    collisionsAvoided += world.stats().collisionsLastTick; // update collisions avoided
                    world.step();
                    accumulator -= parameters.dt; // continue to decrement
                }
            }
            window.clear();
            drawWindow(world, window, font);

            // update collisions avoided
            collisionText.setString(
                "Next position overlap fixes: " +
                std::to_string(collisionsAvoided)
            );

            window.draw(collisionText);
            window.display();

            // Set the frame title
            window.setTitle(
                "AMRSim | +/-: Speed | T: Cycle threads | R: Add 10 robots | Space: Pause/Resume | Esc: Quit | Robots: " + std::to_string(world.robots().size()) +
                " | Threads: " + std::to_string(world.threadCount()) +
                " | Tick: " + std::to_string(world.stats().lastTickMs) + " ms" +
                " | Speed: " + std::to_string(speed) +
                (paused ? " | PAUSED" : "")
            );
        }
        return 0;
    }
    else{
        return 1;
    }
}
