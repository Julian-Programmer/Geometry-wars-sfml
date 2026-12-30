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
    void sRender();
    void spawnPlayer();
    void sMovement();
    void sUserInput();
    std::shared_ptr<Entity> player;
public:
    Game();
    void run();
};