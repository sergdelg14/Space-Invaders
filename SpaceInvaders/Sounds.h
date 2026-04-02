//
// Created by Sergio Delgado on 11/29/25.
//

#ifndef SPACEINVADERS_SOUNDS_H
#define SPACEINVADERS_SOUNDS_H

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <map>
#include <string>
enum SoundType {START_SCREEN, ACCEPT, BACK_GROUND, FLY, SHOT, HIT, GAME_OVER, LEVEL_CLEARED};
class Sounds {
    inline static std::map<SoundType, sf::SoundBuffer> _soundBuffers;
    inline static std::map<SoundType, std::unique_ptr<sf::Sound>> _sounds;
    inline static sf::Music _music;

    static std::string getFilePath(SoundType sound);
    static void load(SoundType sound);

public:
    static void playSound(SoundType sound);
    static void playMusic(const std::string &filepath, const std::string &filepath2, bool loop);
    static void playMusic(const std::string& filepath, bool loop = true);
    static void stopMusic();
    static void cleanup();
};


#endif //SPACEINVADERS_SOUNDS_H