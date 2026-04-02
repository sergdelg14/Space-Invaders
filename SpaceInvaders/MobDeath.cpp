//
// Created by Sergio Delgado on 11/28/25.
//

#include "MobDeath.h"

MobDeath::MobDeath(const sf::Texture &texture, float x, float y) : _sprite(texture) {
    sf::Vector2u size = texture.getSize();
    _sprite.setOrigin({size.x / 2.f, size.y / 2.f});
    _sprite.setPosition({x, y});
    _sprite.setScale({0.7f, 0.7f});
}

bool MobDeath::isFinished() const {
    return _lifeClock.getElapsedTime().asSeconds() >_lifetime;
}

void MobDeath::draw(sf::RenderWindow &window) {
    window.draw(_sprite);
}
