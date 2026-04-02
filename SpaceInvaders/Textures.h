//
// Created by Sergio Delgado on 11/12/25.
//

#ifndef SPACEINVADERS_TEXTURES_H
#define SPACEINVADERS_TEXTURES_H
#include <SFML/Graphics.hpp>
#include <map>
#include <vector>
enum Skin {CANON, FLY1, FLY2, FLY3, FLY4, FIREBALL, FIRE, GAMEOVER, BACKGROUND, START, LEVELCLEAR};
class Textures {
    inline static std::map<Skin, sf::Texture> _skins;
    static std::string getFilePath(Skin skin);
    static void load(Skin skin);

public:
    static void cleanup();
    static sf::Texture& get(Skin skin);
};


#endif //SPACEINVADERS_TEXTURES_H