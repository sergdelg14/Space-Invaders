#include <iostream>
#include <SFML/Graphics.hpp>
#include "FireFlies.h"
#include <ctime>

int main() {
    srand(static_cast<unsigned>(time(nullptr)));
    FireFlies game;
    game.run();
    return 0;
}