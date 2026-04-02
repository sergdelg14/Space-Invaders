//
// Created by Sergio Delgado on 11/28/25.
//

#ifndef SPACEINVADERS_MOBDEATH_H
#define SPACEINVADERS_MOBDEATH_H
#include "Textures.h"

class MobDeath {
    sf::Sprite _sprite;
    sf::Clock _lifeClock;
    float _lifetime = 0.3f;

public:
    MobDeath(const sf::Texture& texture, float x, float y);
    bool isFinished() const;
    void draw(sf::RenderWindow& window);

};


#endif //SPACEINVADERS_MOBDEATH_H