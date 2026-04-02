//
// Created by Sergio Delgado on 11/26/25.
//

#ifndef SPACEINVADERS_FIREFLIES_H
#define SPACEINVADERS_FIREFLIES_H
#include <SFML/Graphics.hpp>
#include "Textures.h"
#include "Projectile.h"
#include "Mobs.h"
#include "Player.h"
#include "StateManager.h"
#include "MobDeath.h"
#include "Sounds.h"
#include <iostream>

class FireFlies {
    Player _p;
    std::vector<Projectile> _projectiles;
    std::vector<Mobs> _mobs;
    std::vector<MobDeath> _death;
    sf::Clock _gameClock, _transitionClock, _fxClock;
    sf::Vector2u _windowSize;
    sf::RenderWindow _window;
    int rows = 4, cols = 6;
    const int maxCols = 32;
    const float spacingX = 100.f;
    const float spacingY = 50.f;
    bool _gameOver = false;
    bool _showSplash = true;
    bool _transition = false;
    bool _gameWon = false;
    bool _levelCleared = false;
    bool _levelAdvance = false;
    float _transitionDelay = 1.0f, _fxTransition = 3.0f;

public:
    FireFlies();
    void run();
    void handleEvents();
    void update();
    void render();
    void initializeMobs();
    void checkCollisions();
    void nextLevel();
    void restart();

};


#endif //SPACEINVADERS_FIREFLIES_H