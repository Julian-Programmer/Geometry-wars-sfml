#include "Game.h"

Game::Game()
    : window(sf::VideoMode({1280, 720}), "Geometry Wars")
{
    window.setFramerateLimit(60);
}

void Game::run()
{
    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if(event->is<sf::Event::Closed>())
            {
                window.close();
            }
        }
        manager.update();
        sRender();
    }
}

void Game::sRender()
{
    window.clear();
    window.display();
}

