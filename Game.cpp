#include "Game.h"
#include <algorithm>

Game::Game()
    : window(sf::VideoMode({1280, 720}), "Geometry Wars")
{
    window.setFramerateLimit(60);
    if (music.openFromFile("Game_music.mp3"))
    {
        music.play();
    }
    music.setLooping(true);
    spawnPlayer();
}

void Game::run()
{
    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }

            else if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>())
            {
                if (keyPressed->scancode == sf::Keyboard::Scancode::Escape)
                {
                    window.close();
                }
            }

        }
        sUserInput();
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
    e->cTransform = std::make_shared<CTransform>(Vec2(1280/2, 720/2), Vec2(0, 0), 0.0);
    e->cShape = std::make_shared<CShape>(75.0, 4, sf::Color(60, 60, 255), sf::Color(255, 255, 255), 5);
    e->cInput = std::make_shared<CInput>();
    player = e;
}

void Game::sMovement()
{
    player->cTransform->velocity = Vec2(0, 0);

    if (player->cInput->up)
    {
        player->cTransform->velocity.y = -1;
    }

    if (player->cInput->down)
    {
        player->cTransform->velocity.y = 1;
    }

    if (player->cInput->right)
    {
        player->cTransform->velocity.x = 1;
    }

    if (player->cInput->left)
    {
        player->cTransform->velocity.x = -1;
    }

    player->cTransform->velocity.normalize();
    player->cTransform->velocity *= 5;

    for (auto& e : manager.getEntities())
    {
        e->cTransform->angle += 0.5;
        e->cTransform->pos += e->cTransform->velocity;
        e->cTransform->pos.x = std::clamp(e->cTransform->pos.x, player->cShape->circle.getRadius(), 1205.f);
        e->cTransform->pos.y = std::clamp(e->cTransform->pos.y, player->cShape->circle.getRadius(), 645.f);
        
    }
}

void Game::sUserInput()
{
    player->cInput->up = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W);
    player->cInput->down = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S);
    player->cInput->right = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D);
    player->cInput->left = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A);
}