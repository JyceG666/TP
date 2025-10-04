/*
 * La classe `TextInput` permet de créer un champ dans lequel
 * l'utilisateur peut saisir du texte.
 */

#pragma once
#include "Drawable.h"
#include <SFML/Graphics.hpp>
#include <string>

class TextInput : public Drawable {
private:
    sf::Clock _clock;
    sf::Text _text;
    sf::Text _cursor;
    int _maxTextLength;
public:
    TextInput();
    void setPosition(int x, int y) override;
    void setColor(const sf::Color& color);
    void setFontSize(int size);
    void setMaxTextLength(int length);
    int getX() const override;
    int getY() const override;
    int getWidth() const override;
    int getHeight() const override;
    std::string getText() const;
    void update(const UserInput& userInput) override;
    void render(sf::RenderWindow& window) override;
};