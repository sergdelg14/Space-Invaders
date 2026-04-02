//
// Created by Sergio Delgado on 11/29/25.
//

#include "Sounds.h"


std::string Sounds::getFilePath(SoundType sound) {
    switch (sound) {
        case ACCEPT: return "assets/sounds/Accept.wav";
        case START_SCREEN: return "assets/sounds/StartSong.wav";
        case BACK_GROUND: return "assets/sounds/FireFliesSong.mp3";
        case FLY: return "assets/sounds/FlySound.wav";
        case SHOT: return "assets/sounds/FireBall.wav";
        case HIT: return "assets/sounds/Hit.wav";
        case GAME_OVER: return "assets/sounds/GameOver.wav";
        case LEVEL_CLEARED: return "assets/sounds/GameOver.wav";
        default: throw std::runtime_error("Unknown sound type");
    }
}

void Sounds::load(SoundType sound) {
    if (_soundBuffers.count(sound) < 1) {
        if (!_soundBuffers[sound].loadFromFile(getFilePath(sound))) {
            throw std::runtime_error("Failed to load sound: " + getFilePath(sound));
        }
        _sounds[sound] = std::make_unique<sf::Sound>(_soundBuffers[sound]);
    }
}

void Sounds::playSound(SoundType sound) {
    load(sound);
    _sounds[sound]->play();
}

void Sounds::playMusic(const std::string &filepath, bool loop) {
    if (!_music.openFromFile(filepath)) {
        throw std::runtime_error("Failed to load music: " + filepath);
    }
    _music.setLooping(loop);
    _music.play();
}

void Sounds::stopMusic() {
    _music.stop();
}

void Sounds::cleanup() {
    _music.stop();
    _soundBuffers.clear();
    _sounds.clear();
}
