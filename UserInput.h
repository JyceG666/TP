/*
 * La classe `UserInput` contient des informations sur les événements
 * d'entrée détectés par la fenêtre SFML durant le frame courant.
 */

#pragma once

#include <SFML/Graphics.hpp>

class UserInput {
private:
    // Indique si la souris a été cliquée durant le frame courant
    bool _mouseClicked;

    // Position actuelle de la souris
    sf::Vector2i _mousePosition;

    // Caractère saisi par l'utilisateur durant le frame courant
    sf::String _textEntered;

    // Touche enfoncée par l'utilisateur durant le frame courant
    sf::Keyboard::Key _keyPressed;
public:
    UserInput();
    void setMouseClicked(bool clicked);
    bool getMouseClicked() const;
    void setMousePosition(const sf::Vector2i& position);
    sf::Vector2i getMousePosition() const;
    void setTextEntered(sf::String textEntered);
    sf::String getTextEntered() const;
    void setKeyPressed(sf::Keyboard::Key key);
    sf::Keyboard::Key getKeyPressed() const;
};