#include "Assets.h"
#include <iostream>

using namespace std;

Assets::Assets() {
    if (!_font.openFromFile("assets/CourierPrime.ttf")) {
        cerr << "Error loading font" << endl;
    }
}

const sf::Font& Assets::getFont() const {
    return _font;
}


const Assets& Assets::getInstance() {
    static Assets instance;
    return instance;
}
