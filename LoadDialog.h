/*
 * Boîte de dialogue qui apparaît à l'écran lors d'un clic sur le bouton `Charger`
 * pour permettre à l'utilisateur de saisir le nom du fichier à charger.
 */

#pragma once

#include "Drawable.h"
#include <string>
#include <SFML/Graphics.hpp>
#include "TextInput.h"

class LoadDialog : public Drawable {
private:
    sf::RectangleShape _rectangle;
    sf::Text _label;
    TextInput _textInput;
    bool _isVisible;
public:
    LoadDialog();
    void show();
    void hide();
    bool isVisible() const;
    std::string getInputText() const;

    int getX() const override;
    int getY() const override;
    int getWidth() const override;
    int getHeight() const override;
    void setPosition(int x, int y) override;

    void update(const UserInput &userInput) override;
    void render(sf::RenderWindow &window) override;
};