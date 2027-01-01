#include "Game.h"
#include <algorithm>
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <cmath>

Game::Game()
    : window(sf::VideoMode({1280, 720}), "Geometry Wars")
{
    window.setFramerateLimit(60);
    // if (music.openFromFile("Game_music.mp3"))
    // {
    //     music.play();
    // }
    // music.setLooping(true);
    srand(static_cast<unsigned int>(time(nullptr)));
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

            else if (const auto* mouseButtonPressed = event->getIf<sf::Event::MouseButtonPressed>())
            {
                if (mouseButtonPressed->button == sf::Mouse::Button::Left)
                {
                    spawnBullet(Vec2(mouseButtonPressed->position.x, mouseButtonPressed->position.y));
                }
            }

        }
        sUserInput();
        manager.update();
        sMovement();
        sLifeSpan();
        sEnemySpawner(enemy_timer);
        sCollision();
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
        if (e->cLifeSpan)
        {
            const float ratio = float(e->cLifeSpan->remaining) / float(e->cLifeSpan->total);
            auto fillColor = e->cShape->circle.getFillColor();
            auto outlineColor = e->cShape->circle.getOutlineColor();
            outlineColor.a = 255 * ratio;
            fillColor.a = 255 * ratio;
            e->cShape->circle.setFillColor(fillColor);
            e->cShape->circle.setOutlineColor(outlineColor);
        }
        window.draw(e->cShape->circle);
    }
    window.display();
}

void Game::spawnPlayer()
{
    auto e = manager.addEntity("player");
    e->cTransform = std::make_shared<CTransform>(Vec2(1280/2, 720/2), Vec2(0, 0), 0.0);
    e->cShape = std::make_shared<CShape>(50.0, 4, sf::Color(60, 60, 255), sf::Color(255, 255, 255), 5);
    e->cInput = std::make_shared<CInput>();
    e->cCollision = std::make_shared<CCollision>(50);
    player = e;
}

void Game::spawnBullet(Vec2 mouse)
{
    Vec2 bullet_velocity = mouse - player->cTransform->pos;
    bullet_velocity.normalize();
    bullet_velocity *= 15;
    auto e = manager.addEntity("bullet");
    e->cTransform = std::make_shared<CTransform>(player->cTransform->pos, bullet_velocity, 0.0);
    e->cShape = std::make_shared<CShape>(10.0, 32, sf::Color(255, 255, 255), sf::Color(255, 255, 255), 1);
    e->cLifeSpan = std::make_shared<CLifeSpan>(60);
    e->cCollision = std::make_shared<CCollision>(10);
}

void Game::spawnEnemy()
{
    auto e = manager.addEntity("enemy");
    int max_x = 1250;
    int max_y = 690;
    int min_xy = 30;
    float pos_x = randInt(min_xy, max_x);
    float pos_y = randInt(min_xy, max_y);
    float vel_x = randInt(-3, 3);
    float vel_y = randInt(-3, 3);
    float color_r = randInt(0, 255);
    float color_g = randInt(0, 255);
    float color_b = randInt(0, 255);
    int vertices = randInt(3, 6);
    e->cTransform = std::make_shared<CTransform>(Vec2(pos_x, pos_y), Vec2(vel_x, vel_y), 0.0);
    e->cShape = std::make_shared<CShape>(30.0, vertices, sf::Color(color_r, color_g, color_b), sf::Color(255, 255, 255), 2);
    e->cCollision = std::make_shared<CCollision>(30);

}

void Game::spawnFragments(const Entity& enemy)
{
    for (auto f = 0; f < enemy.cShape->circle.getPointCount(); f++)
    {
        auto e = manager.addEntity("miniEnemy");
        const float PI = 3.14159265f;
        float angle = (f*2*PI) / enemy.cShape->circle.getPointCount();
        float vel_x = cos(angle);
        float vel_y = sin(angle);
        Vec2 vel = Vec2(vel_x, vel_y);
        vel *= 5;
        e->cTransform = std::make_shared<CTransform>(enemy.cTransform->pos, vel, enemy.cTransform->angle);
        e->cShape = std::make_shared<CShape>(enemy.cCollision->radius / 2, enemy.cShape->circle.getPointCount(),
        enemy.cShape->circle.getFillColor(), enemy.cShape->circle.getOutlineColor(), enemy.cShape->circle.getOutlineThickness() / 2);
        e->cLifeSpan = std::make_shared<CLifeSpan>(30);
        e->cCollision = std::make_shared<CCollision>(enemy.cCollision->radius / 2);
    }
}

void Game::sEnemySpawner(int& timer)
{
    timer += 1;
    if (timer >= 60)
    {
        spawnEnemy();
        timer = 0;
    }
}

int Game::randInt(int min, int max)
{
    return std::rand() % (max - min + 1) + min;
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
        e->cTransform->angle += 2.0;
        e->cTransform->pos += e->cTransform->velocity;
    }

    for (auto& e : manager.getEntities("enemy"))
    {
        if (e->cTransform->pos.x < 30 || e->cTransform->pos.x > 1250)
        {
            e->cTransform->velocity.x *= -1;
        }
        
        if (e->cTransform->pos.y <= 30 || e->cTransform->pos.y >= 690)
        {
            e->cTransform->velocity.y *= -1;
        }
    }
    player->cTransform->pos.x = std::clamp(player->cTransform->pos.x, player->cShape->circle.getRadius(), 1230.f);
    player->cTransform->pos.y = std::clamp(player->cTransform->pos.y, player->cShape->circle.getRadius(), 670.f);
        
}

void Game::sCollision()
{
    for (auto& b : manager.getEntities("bullet"))
    {
        for (auto& e : manager.getEntities("enemy"))
        {
            if ((b->cTransform->pos.dist(e->cTransform->pos) <= b->cCollision->radius + e->cCollision->radius) && e->isAlive())
            {
                b->destroy();
                e->destroy();
                spawnFragments(*e);
                break;
            }
        }
    }

    for (auto& e : manager.getEntities("enemy"))
    {
        if ((e->cTransform->pos.dist(player->cTransform->pos) <= e->cCollision->radius + player->cCollision->radius) && e->isAlive())
        {
            e->destroy();
            player->destroy();
            spawnPlayer();
        }
    }
}

void Game::sUserInput()
{
    player->cInput->up = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W);
    player->cInput->down = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S);
    player->cInput->right = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D);
    player->cInput->left = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A);
}

void Game::sLifeSpan()
{
    for (auto& e : manager.getEntities())
    {
        if (e->cLifeSpan)
        {
            e->cLifeSpan->remaining -= 1;
            if (e->cLifeSpan->remaining <= 0)
            {
                e->destroy();
            }
        }
    }
}