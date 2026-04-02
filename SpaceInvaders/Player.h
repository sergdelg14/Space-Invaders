//
// Created by Sergio Delgado on 11/9/25.
//

#ifndef SPACEINVADERS_PLAYER_H
#define SPACEINVADERS_PLAYER_H
#include "Textures.h"
#include "StateManager.h"
#include "Projectile.h"
#include "Sounds.h"

class Player : public sf::Sprite, public StateManager {
    void animate();
    sf::Keyboard::Key _left = sf::Keyboard::Key::Left,
    _right = sf::Keyboard::Key::Right, _space = sf::Keyboard::Key::Space;
    sf::IntRect int_rect;
    int _rows, _cols;
    sf::Clock _clock, _moveClock, _shootClock;
    float _speed = 350.f, _animSpeed = 90.f, _shootCooldown = 850.f;
    sf::Vector2f positionOffset = {0.f, 0.f};
public:
    std::optional<Projectile> shoot(const sf::Texture& projectileTexture);

    float get_speed() const;

    sf::Keyboard::Key get_left() const;

    void set_left(sf::Keyboard::Key left);

    sf::Keyboard::Key get_right() const;

    void set_right(sf::Keyboard::Key right);

    Player(int cols, int rows, sf::Texture& img);

    void handleEvent(sf::RenderWindow& window, const std::optional<sf::Event> &event);

    void update(float windowWidth);
};


#endif //SPACEINVADERS_PLAYER_H