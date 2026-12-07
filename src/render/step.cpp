// Author: Nabil Mouss
// Date: 12/6/26
// GT username: nmouss3

#include <iostream>
#include <SFML/Graphics.hpp>
#include <sim/World.hpp>
#include <sim/Robot.hpp>

void drawWindow(World& world, sf::RenderWindow &window, sf::Font& font){
    const std::vector<Robot> robots = world.robots(); // get the list of all the robots

    // create the label for each robot
    sf::Text workingLabel("WORKING", font, 12);
    workingLabel.setFillColor(sf::Color::White);

    // create robot that is pending 
    sf::RectangleShape pendingPickup(sf::Vector2f(10.f, 10.f));
    sf::CircleShape pendingDropoff(6.f, 3);

    for (const Robot& r : robots){

        sf::CircleShape robotShape; // the object to update
        sf::RectangleShape pickupLocation; // highlight pickup
        sf::CircleShape dropoffLocation; // highlight dropoff

        std::optional<Mission> locations = r.mission();

        float radius = r.radius();
        Vec2 currPos = r.position();
        RobotState state = r.state();

        switch (state)
        {
            case RobotState::Idle:
                robotShape.setFillColor(sf::Color(128, 128, 128));
                break;

            case RobotState::ToPickup:
                robotShape.setFillColor(sf::Color::Blue);
                break;

            case RobotState::Working:
                robotShape.setFillColor(sf::Color(255, 165, 0));
                break;

            case RobotState::ToDropoff:
                robotShape.setFillColor(sf::Color::Green);
                break;
        }
        robotShape.setRadius(radius);
        robotShape.setOrigin(radius, radius); // center origin
        robotShape.setPosition(currPos.x, currPos.y); // where the circle gets positioned on the map
        window.draw(robotShape); // finally draw

        if (!locations){
            continue;
        }
        else{
            Vec2 pickup = locations->pickup;
            Vec2 dropoff = locations->dropoff;

            // pick up locations are hollow squares
            pickupLocation.setSize(sf::Vector2f(10.f, 10.f));
            pickupLocation.setOrigin(5.f, 5.f);
            pickupLocation.setFillColor(sf::Color::Transparent);
            pickupLocation.setOutlineThickness(-2.f); // inner thickness
            pickupLocation.setOutlineColor(sf::Color::Blue);
            pickupLocation.setPosition(pickup.x, pickup.y);
            window.draw(pickupLocation);

            // drop off locations are triangles
            dropoffLocation.setRadius(6.f);
            dropoffLocation.setPointCount(3); // triangle
            dropoffLocation.setOrigin(6.f, 6.f);
            dropoffLocation.setFillColor(sf::Color::Green);
            dropoffLocation.setPosition(dropoff.x, dropoff.y);
            window.draw(dropoffLocation);
        }
        if (state == RobotState::ToPickup || state == RobotState::ToDropoff){
            Vec2 target = r.target(); // create a vector for the target
            sf::Vertex line[] = { // create a vertex
                sf::Vertex(sf::Vector2f(currPos.x, currPos.y),sf::Color(255, 255, 255, 50)), // AI generated color
                sf::Vertex(sf::Vector2f(target.x, target.y),sf::Color(255, 255, 255, 50)) // AI generated color
            };
            window.draw(line, 2, sf::Lines); // draw the line with vertex count of 2
        }

        // AI helped debug this block bruh
        // This makes the direction of the robot show, useful when redirecting due to traffic
        Vec2 velocity = r.velocity();
        if (velocity.lengthSq() > 0.001f)
        {
            Vec2 direction = velocity.normalized();
            Vec2 end = currPos + direction * (radius + 5.f);

            sf::Vertex heading[] = {
                sf::Vertex(
                    sf::Vector2f(currPos.x, currPos.y),
                    sf::Color::White
                ),
                sf::Vertex(
                    sf::Vector2f(end.x, end.y),
                    sf::Color::White
                )
            };
            window.draw(heading, 2, sf::Lines);
        }

        if (state == RobotState::Working)
        {
            sf::FloatRect bounds = workingLabel.getLocalBounds();

            workingLabel.setOrigin(
                bounds.left + bounds.width / 2.f,
                bounds.top + bounds.height
            );
            workingLabel.setPosition(
                currPos.x,
                currPos.y - radius - 4.f
            );

            window.draw(workingLabel);
        }
    }
}

void step(World& world, sf::RenderWindow &window, sf::Font &font){
    window.clear();
    // Now draw it
    drawWindow(world, window, font);

    window.display();
}

void keyEvent(sf::Event event, World& world, sf::RenderWindow &window, float& speed, bool& paused){
    switch(event.key.code){
        case sf::Keyboard::Escape:
            window.close();
            break;

        case sf::Keyboard::Equal:
            // add 0.25 to the speed of the simulation, cap at 8.
            speed = std::min(speed + 0.25f, 8.f);
            break;
        
        case sf::Keyboard::Hyphen:
            // subtract 0.25 to the speed of the simulation, min at 0.25.
            speed = std::max(speed - 0.25f, 0.25f);
            break;
        
        case sf::Keyboard::T:
        {
            int threads = world.threadCount();
            if (threads == 1 || threads > 8){
                world.setThreadCount(2);
            }
            else if (threads >= 8){ // if thread count is 8 go back to 1
                world.setThreadCount(1);
            }
            else{
                world.setThreadCount(threads + 2); // increment up to 8
            }
            break;
        }
        
        case sf::Keyboard::R:
            if (world.robots().size() >= 250){ // capping the simulation to 250 robots
                break;
            }
            world.addRobots(10); // add + 10 to the robot count
            break;
        
        case sf::Keyboard::Space:
            paused = !paused;
            break;

        default:
            break;
    }
}
