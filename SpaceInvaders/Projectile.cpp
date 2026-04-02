//
// Created by Sergio Delgado on 11/20/25.
//

#include "Projectile.h"

Projectile::Projectile(const sf::Texture& texture) : _sprite(texture){
    isActive = true;
    _sprite.setScale({0.7f, 0.7f});
    sf::Vector2u size = texture.getSize();
    _sprite.setOrigin({size.x / 2.f, size.y / 2.f});
}

void Projectile::setPosition(float x, float y) {
    _sprite.setPosition({x, y});
}

void Projectile::update(float dt) {
    _sprite.move({0.f, -speed * dt});

    if (_sprite.getPosition().y < -50) {
        isActive = false;
    }
}

void Projectile::draw(sf::RenderWindow& window) {
    window.draw(_sprite);
}

sf::FloatRect Projectile::getBounds() const {
    return _sprite.getGlobalBounds();
}

sf::FloatRect Projectile::getCollisionBounds() const {
    sf::FloatRect bounds = _sprite.getGlobalBounds();

    float newWidth = bounds.size.x * _collisionScale;
    float newHeight = bounds.size.y * _collisionScale;

    float offsetX = (bounds.size.x - newWidth) / 2.f;
    float offsetY = (bounds.size.y - newHeight) / 2.f;

    return sf::FloatRect({bounds.position.x + offsetX, bounds.position.y + offsetY}, {newWidth, newHeight});
}

