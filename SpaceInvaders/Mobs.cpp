//
// Created by Sergio Delgado on 11/13/25.
//

#include "Mobs.h"
#include <cstdlib>

Mobs::Mobs(const sf::Texture& texture) : _mob(texture) {
    sf::Vector2u size = texture.getSize();
    _mob.setOrigin({size.x / 2.f, size.y / 2.f});

    _speed = 400.f + (rand() % 200);
    _direction = (rand() % 2 == 0) ? 1.f : -1.f;
}
void Mobs::setPosition(float x, float y) {
    _mob.setPosition({x, y});
}
sf::Vector2f Mobs::getPosition() const {
    return _mob.getPosition();
}

void Mobs::setScale(float x, float y) {
    _mob.setScale({x, y});
}

void Mobs::update(float dt, float windowWidth) {
    _mob.move({_speed * _direction * dt, 0.f});

    sf::FloatRect bounds = _mob.getGlobalBounds();
    float leftEdge = bounds.position.x;
    float rightEdge = bounds.position.x + bounds.size.x;

    if (leftEdge < 0) {
        _borderHitCount++;

        if (_borderHitCount >= _hitsBeforeStep) {
            _mob.setPosition({bounds.size.x / 2, _mob.getPosition().y + bounds.size.y});
            _borderHitCount = 0;
        } else {
            _mob.setPosition({bounds.size.x / 2, _mob.getPosition().y});
        }

        _direction = 1.f;
    }
    else if (rightEdge > windowWidth) {
        _borderHitCount++;

        if (_borderHitCount >= _hitsBeforeStep) {
            _mob.setPosition({windowWidth - bounds.size.x / 2, _mob.getPosition().y + bounds.size.y});
            _borderHitCount = 0;
        } else {
            _mob.setPosition({windowWidth - bounds.size.x / 2, _mob.getPosition().y});
        }

        _direction = -1.f;
    }
}

void Mobs::draw(sf::RenderWindow& window) {
    window.draw(_mob);
}

sf::FloatRect Mobs::getBounds() const {
    return _mob.getGlobalBounds();
}

sf::FloatRect Mobs::getCollisionBounds() const {
    sf::FloatRect bounds = _mob.getGlobalBounds();

    float newWidth = bounds.size.x * _collisionScale;
    float newHeight = bounds.size.y * _collisionScale;

    float offsetX = (bounds.size.x - newWidth) / 2.f;
    float offsetY = (bounds.size.y - newHeight) / 2.f;

    return sf::FloatRect({bounds.position.x + offsetX, bounds.position.y + offsetY}, {newWidth, newHeight});
}