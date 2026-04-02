//
// Created by Sergio Delgado on 11/26/25.
//

#include "FireFlies.h"

FireFlies::FireFlies() : _p(1, 2, Textures::get(CANON)), _window(sf::VideoMode({1140, 960}), "Fire Flies!") {
    _window.setFramerateLimit(60);
    _windowSize = _window.getSize();
    _p.setPosition({static_cast<float>(_windowSize.x) / 2, static_cast<float>(_windowSize.y)});
    _p.setScale({0.5f, 0.5f});

    Sounds::playMusic("assets/sounds/StartSong.wav", true);

    initializeMobs();
}

void FireFlies::run() {
    while (_window.isOpen()) {
        handleEvents();
        update();
        render();
    }

    _projectiles.clear();
    _mobs.clear();

    Sounds::cleanup();
    Textures::cleanup();
}

void FireFlies::handleEvents() {
    while (const std::optional event = _window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            _window.close();
            return;
        }
    }
}

void FireFlies::update() {
    if (_showSplash && !_levelAdvance) {
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space)) {
            _showSplash = false;
            _transition = true;
            _transitionClock.restart();

            Sounds::stopMusic();
            Sounds::playSound(ACCEPT);
        }
        return;
    }

    if (_levelCleared) {
        static sf::Clock levelClearedClock;
        static bool levelClearedJustStarted = true;

        if (levelClearedJustStarted) {
            levelClearedClock.restart();
            levelClearedJustStarted = false;
        }

        if (levelClearedClock.getElapsedTime().asSeconds() > 0.5f) {
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Enter)) {
                _levelCleared = false;
                levelClearedJustStarted = true;

                if (_gameWon) {
                    restart();
                } else {
                    nextLevel();
                }
                return;
            }
        }
        return;
    }
    if (_gameOver) {
        static sf::Clock gameOverClock;
        static bool gameOverJustStarted = true;

        if (gameOverJustStarted) {
            gameOverClock.restart();
            gameOverJustStarted = false;
        }

        if (gameOverClock.getElapsedTime().asSeconds() > 0.5f) {
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Y)) {
                restart();
                gameOverJustStarted = true;
                return;
            } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::N)) {
                _window.close();
                return;
            }
        }
        return;
    }

    if (_transition) {
        if (_transitionClock.getElapsedTime().asSeconds() > _transitionDelay) {
            _transition = false;
            Sounds::playMusic("assets/sounds/FireFliesSong.mp3", true);
            Sounds::playSound(FLY);
            _fxClock.restart();
        }
        return;
    }

    if (_fxClock.getElapsedTime().asSeconds() > _fxTransition && !_gameOver) {
        Sounds::playSound(FLY);
        _fxClock.restart();
    }

    if (_gameOver) {
        return;
    }

    float dt = _gameClock.restart().asSeconds();
    _p.update(_windowSize.x);

    if (auto proj = _p.shoot(Textures::get(FIREBALL))) {
        _projectiles.push_back(*proj);
    }

    for (auto& mob: _mobs) {
        mob.update(dt, static_cast<float>(_windowSize.x));
    }

    for (auto& proj : _projectiles) {
        proj.update(dt);
    }

    checkCollisions();

    _projectiles.erase(std::remove_if(_projectiles.begin(), _projectiles.end(),
        [](const Projectile& p) { return !p.isActive; }), _projectiles.end());

    _mobs.erase(std::remove_if(_mobs.begin(), _mobs.end(),
        [](const Mobs& m) { return !m.isActive; }), _mobs.end());

    _death.erase(std::remove_if(_death.begin(), _death.end(),
        [](const MobDeath& d) { return d.isFinished(); }), _death.end());

    if (_mobs.empty() && !_gameOver && !_showSplash && !_transition && !_levelCleared) {
        _levelCleared = true;

        if (cols >= maxCols) {
            _gameWon = true;
        }

        Sounds::stopMusic();
        Sounds::playSound(ACCEPT);
    }
}

void FireFlies::checkCollisions() {
    for (auto& proj : _projectiles) {
        if (!proj.isActive) continue;

        for (auto& mob : _mobs) {
            if (!mob.isActive) continue;

            sf::FloatRect projBounds = proj.getCollisionBounds();
            sf::FloatRect mobBounds = mob.getCollisionBounds();

            if (projBounds.position.x < mobBounds.position.x + mobBounds.size.x &&
                projBounds.position.x + projBounds.size.x > mobBounds.position.x &&
                projBounds.position.y < mobBounds.position.y + mobBounds.size.y &&
                projBounds.position.y + projBounds.size.y > mobBounds.position.y) {
                proj.isActive = false;
                mob.isActive = false;
                Sounds::playSound(HIT);

                MobDeath effect(Textures::get(FIRE), mob.getPosition().x, mob.getPosition().y);
                _death.push_back(effect);
                break;
                }
        }
    }
    if (!_gameOver) {
        sf::FloatRect playerBounds = _p.getGlobalBounds();
        for (auto& mob : _mobs) {
            if (!mob.isActive) continue;

            sf::FloatRect mobBounds = mob.getCollisionBounds();

            if (playerBounds.position.x < mobBounds.position.x + mobBounds.size.x &&
                playerBounds.position.x + playerBounds.size.x > mobBounds.position.x &&
                playerBounds.position.y < mobBounds.position.y + mobBounds.size.y &&
                playerBounds.position.y + playerBounds.size.y > mobBounds.position.y) {

                _gameOver = true;
                Sounds::stopMusic();
                Sounds::playSound(GAME_OVER);

                return;
                }
        }
    }
}

void FireFlies::render() {
        _window.clear();

        if (_showSplash || _transition) {
            sf::Sprite logoSprite(Textures::get(START));
            _window.draw(logoSprite);
        } else if (_levelCleared) {
            sf::Sprite levelClearedSprite(Textures::get(LEVELCLEAR));
            _window.draw(levelClearedSprite);
        } else if (_gameOver) {
            sf::Sprite gameOverSprite(Textures::get(GAMEOVER));
            _window.draw(gameOverSprite);
        } else {
            sf::Sprite backgroundSprite(Textures::get(BACKGROUND));
            _window.draw(backgroundSprite);

            for (auto& mob : _mobs) {
                mob.draw(_window);
            }

            for (auto& effect : _death) {
                effect.draw(_window);
            }

            for (auto& proj : _projectiles) {
                proj.draw(_window);
            }

            _window.draw(_p);
        }

        _window.display();
    }

void FireFlies::initializeMobs() {

        float totalGridWidth = (cols - 1) * spacingX;
        float totalGridHeight = (rows - 1) * spacingY;

        float startX = (_windowSize.x - totalGridWidth)  / 2.f;
        float startY = 100.f;

        Skin flyTextures[] = {FLY1, FLY2, FLY3, FLY4};

        for (int row = 0;row < rows; row++) {
            for (int col = 0; col < cols; col++) {
                Skin randomFly = flyTextures[rand() % 4];

                Mobs mob(Textures::get(randomFly));
                mob.setScale(0.7f, 0.7f);
                mob.setPosition(startX + col * spacingX, startY + row * spacingY);

                _mobs.push_back(mob);
            }
        }
    }

void FireFlies::nextLevel() {
    if (cols < maxCols) {
        cols = static_cast<int>(cols * 1.5);
        if (cols > maxCols) {
            cols = maxCols;
        }
    }

    _projectiles.clear();
    _mobs.clear();
    _death.clear();

    initializeMobs();

    _p.setPosition({static_cast<float>(_windowSize.x) / 2, static_cast<float>(_windowSize.y)});

    _gameClock.restart();
}

void FireFlies::restart() {
    _projectiles.clear();
    _mobs.clear();
    _death.clear();

    _gameOver = false;
    _showSplash = false;
    _transition = false;
    _levelAdvance = false;
    _levelCleared = false;
    _gameWon = false;

    cols = 6;

    initializeMobs();

    _p.setPosition({static_cast<float>(_windowSize.x) / 2, static_cast<float>(_windowSize.y)});

    Sounds::stopMusic();
    Sounds::playMusic("assets/sounds/FireFliesSong.mp3", true);
    Sounds::playSound(FLY);

    _gameClock.restart();
    _fxClock.restart();
}
