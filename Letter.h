/*
 * La classe `Letter` représente une lettre dans la grille de mots cachés,
 * et donc une case de la grille. Elle hérite de la classe `Drawable` pour
 * pouvoir être dessinée à l'écran. Une lettre peut être sélectionnée par l'utilisateur
 * en cliquant sur celle-ci dans la grille. Une lettre sélectionnée apparaît surlignée
 * en jaune.
 */

#pragma once

#include "Drawable.h"
#include <iostream>

class Letter : public Drawable {
private:
    // Le caractère représenté par cette lettre, soit une lettre de 'A' à 'Z'.
    char _character;

    // Indique si la lettre a été sélectionnée par l'utilisateur.
    bool _isSelected;

    // Rectangle utilisé pour dessiner la case de la lettre.
    sf::RectangleShape _rectangle;

    // Texte utilisé pour dessiner le caractère de la lettre.
    sf::Text _text;

public:
    Letter();
    Letter(char character);

    char getCharacter() const;
    bool isSelected() const;
    void setIsSelected(bool selected);

    void setPosition(int x, int y) override;
    int getX() const override;
    int getY() const override;
    int getWidth() const override;
    int getHeight() const override;
    std::istream& read(std::istream& in);

    void update(const UserInput& userInput) override;
    void render(sf::RenderWindow& window) override;
};

std::istream& operator>>(std::istream& in, Letter& letter);