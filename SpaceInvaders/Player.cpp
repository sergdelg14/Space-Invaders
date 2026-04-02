//
// Created by Sergio Delgado on 11/9/25.
//

#include "Player.h"

std::optional <Projectile> Player::shoot(const sf::Texture& projectileTexture) {
    if (sf::Keyboard::isKeyPressed(_space) && _shootClock.getElapsedTime().asMilliseconds() > _shootCooldown) {
        _shootClock.restart();

        Projectile proj(projectileTexture);

        sf::FloatRect playerBounds = getGlobalBounds();
        float centerX = getPosition().x;
        float topY = getPosition().y - int_rect.size.y / 2;

        proj.setPosition(centerX, topY);

        Sounds::playSound(SHOT);

        return proj;
    }
    return std::nullopt;

}

void Player::animate() {
    if (_clock.getElapsedTime().asMilliseconds() > _animSpeed) {
        if (int_rect.position.y >=  int_rect.size.y * (_rows - 1))
            int_rect.position.y = 0;
        else
            int_rect.position.y += int_rect.size.y;

        _clock.restart();
        sf::Sprite::setTextureRect(int_rect);
    }
}

Player::Player(int cols, int rows, sf::Texture &img) : sf::Sprite(img), _cols(cols), _rows(rows) {
    int_rect.size.x = img.getSize().x / cols;
    int_rect.size.y = img.getSize().y / rows;
    int_rect.position.x = 0;
    int_rect.position.y = 0;
    sf::Sprite::setTextureRect(int_rect);
    setOrigin({int_rect.size.x / 2.f, static_cast<float>(int_rect.size.y)});
}

void Player::update(float windowWidth) {
    positionOffset = {0,0};

    if (sf::Keyboard::isKeyPressed(_left)) {
        positionOffset.x = -_speed;
        enableState(MOVING);
    }
    else if (sf::Keyboard::isKeyPressed(_right)) {
        positionOffset.x = _speed;
        enableState(MOVING);
    }
    else {
        disableState(MOVING);
    }

    float dt = _moveClock.restart().asSeconds();

    if (getState(MOVING)) {
        animate();
        move(positionOffset * dt);

        sf::FloatRect bounds = getGlobalBounds();
        float leftEdge = bounds.position.x;
        float rightEdge = bounds.position.x + bounds.size.x;

        if (leftEdge < 0) {
            setPosition({bounds.size.x / 2, getPosition().y});
        }
        else if (rightEdge > windowWidth) {
            setPosition({windowWidth - bounds.size.x / 2, getPosition().y});
        }
    }
}

float Player::get_speed() const {
    return _speed;
}

sf::Keyboard::Key Player::get_left() const {
    return _left;
}

void Player::set_left(sf::Keyboard::Key left) {
    _left = left;
}

sf::Keyboard::Key Player::get_right() const {
    return _right;
}

void Player::set_right(sf::Keyboard::Key right) {
    _right = right;
}
