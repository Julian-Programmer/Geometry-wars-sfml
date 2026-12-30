#include "Game.h"

Game::Game()
    : window(sf::VideoMode({1280, 720}), "Geometry Wars")
{
    window.setFramerateLimit(60);
    spawnPlayer();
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
        sMovement();
        sRender();
    }
}

void Game::sRender()
{
    window.clear();
    for (auto& e : manager.getEntities())
    {
        e->cShape->circle.setPosition({e->cTransform->pos.x, e->cTransform->pos.y});
        e->cShape->circle.setRotation(sf::degrees(e->cTransform->angle));
        window.draw(e->cShape->circle);
    }
    window.display();
}

void Game::spawnPlayer()
{
    auto e = manager.addEntity("player");
    e->cTransform = std::make_shared<CTransform>(Vec2(1280/2, 720/2), Vec2(2, 1), 0.0);
    e->cShape = std::make_shared<CShape>(75.0, 4, sf::Color(60, 60, 255), sf::Color(255, 255, 255), 5);
}

void Game::sMovement()
{
    for (auto& e : manager.getEntities())
    {
        e->cTransform->angle += 0.5;
        e->cTransform->pos += e->cTransform->velocity;
        
    }
}