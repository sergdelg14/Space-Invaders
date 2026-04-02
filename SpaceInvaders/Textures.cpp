//
// Created by Sergio Delgado on 11/12/25.
//

#include "Textures.h"

std::string Textures::getFilePath(Skin skin) {
    switch (skin) {
        case CANON: return "assets/graphics/Canon.png";
        case FLY1: return "assets/graphics/Fly1.png";
        case FLY2: return "assets/graphics/Fly2.png";
        case FLY3: return "assets/graphics/Fly3.png";
        case FLY4: return "assets/graphics/Fly4.png";
        case FIREBALL: return "assets/graphics/FireBall2.png";
        case FIRE: return "assets/graphics/Fire.png";
        case GAMEOVER: return "assets/graphics/GameOver.png";
        case BACKGROUND: return "assets/graphics/Background.png";
        case START: return "assets/graphics/Start.jpg";
        case LEVELCLEAR: return "assets/graphics/Level_Clear.jpg";

        default: throw std::runtime_error("Unknown skin type");
    }
}

void Textures::load(Skin skin) {
    if (_skins.count(skin) < 1) {
        if (!_skins[skin].loadFromFile(getFilePath(skin))) {
            throw std::runtime_error("Failed to load texture");
        }
    }
}

sf::Texture & Textures::get(Skin skin) {
    load(skin);
    return _skins.at(skin);
}

void Textures::cleanup() {
    _skins.clear();
}