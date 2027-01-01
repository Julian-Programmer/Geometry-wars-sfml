#pragma once

#include<SFML/Graphics.hpp>
#include<SFML/Audio.hpp>
#include "EntityManager.h"


class Game
{
private:
    sf::RenderWindow window;
    sf::Music music;
    EntityManager manager;
    std::shared_ptr<Entity> player;
    void sRender();
    void spawnPlayer();
    void spawnBullet(Vec2 mouse);
    void spawnEnemy();
    void spawnFragments(const Entity& enemy);
    int enemy_timer = 0;
    void sEnemySpawner(int& timer);
    int randInt(int min, int max);
    void sMovement();
    void sCollision();
    void sUserInput();
    void sLifeSpan();
public:
    Game();
    void run();
};