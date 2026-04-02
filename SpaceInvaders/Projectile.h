//
// Created by Sergio Delgado on 11/20/25.
//

#ifndef SPACEINVADERS_PROJECTILE_H
#define SPACEINVADERS_PROJECTILE_H
#include "Textures.h"
#include "StateManager.h"

class Projectile {
    sf::Sprite _sprite;
    float speed = 800.f;
    float _collisionScale = 0.2f;

public:
    Projectile(const sf::Texture& texture);
    void setPosition(float x, float y);
    void update(float dt);
    void draw(sf::RenderWindow& window);
    sf::FloatRect getBounds() const;
    sf::FloatRect getCollisionBounds() const;
    bool isActive = false;
};


#endif //SPACEINVADERS_PROJECTILE_H