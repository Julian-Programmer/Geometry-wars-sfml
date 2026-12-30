#pragma once

#include<SFML/Graphics.hpp>
#include<SFML/Audio.hpp>
#include "EntityManager.h"


class Game
{
private:
    sf::RenderWindow window;
    EntityManager manager;
    void sRender();
    void spawnPlayer();
public:
    Game();
    void run();
};