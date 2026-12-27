#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include "Vec2.h"
#include "Entity.h"
#include "EntityManager.h"

int main()
{
    sf::RenderWindow window(sf::VideoMode({800, 600}), "Assignment 2");

    sf::Music music;

    if (music.openFromFile("spirit-of-bali.mp3"))
    {
        music.play();
    }

    Vec2 position1(800, 600);

    Vec2 position2(400, 300);

    Vec2 position3 = position1 - position2;

    Vec2 position4 = position3 / 3;

    std::cout << position4.x << " " << position4.y << std::endl;

    EntityManager manager;

    manager.addEntity("player");
    manager.addEntity("enemy");
    manager.addEntity("bullet");

    for (auto& e : manager.getEntities())
    {
        std::cout << e->get_id() << " " << e->get_tag() << std::endl;
    }



    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }
        }

        window.clear();
        window.display();
    }

    return 0;
}