/*
 * Classe abstraite `Drawable` permettant de représenter un objet
 * pouvant être dessiné à l'écran.
 */

#pragma once

#include <SFML/Graphics.hpp>
#include "UserInput.h"

class Drawable {
public:
    virtual void setPosition(int x, int y) = 0;
    virtual void update(const UserInput& userInput) = 0;
    virtual void render(sf::RenderWindow& window) = 0;
    virtual int getX() const = 0;
    virtual int getY() const = 0;
    virtual int getWidth() const = 0;
    virtual int getHeight() const = 0;
    virtual ~Drawable() = default;
};