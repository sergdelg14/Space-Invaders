//
// Created by Sergio Delgado on 11/13/25.
//

#ifndef SPACEINVADERS_MOBS_H
#define SPACEINVADERS_MOBS_H
#include "Textures.h"

class Mobs {
    sf::Sprite _mob;
    float _speed = 400.f;
    float _direction = 1.f;
    float _stepdown = 10.f;
    float _collisionScale = 0.2f;
    int _borderHitCount = 0;
    int _hitsBeforeStep = 5;

public:
    Mobs(const sf::Texture& texture);
    void setPosition(float x, float y);
    void setScale(float x, float y);
    void update(float dt, float windowWidth);
    void draw(sf::RenderWindow& window);
    sf::FloatRect getBounds() const;
    sf::FloatRect getCollisionBounds() const;
    sf::Vector2f getPosition() const;
    bool isActive = true;
};


#endif //SPACEINVADERS_MOBS_H