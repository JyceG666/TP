/*
 * La classe `Word` représente un mot à trouver dans la grille de mots cachés.
 * Elle hérite de la classe `Drawable` pour pouvoir être dessinée à l'écran.
 * Un mot peut être marqué comme trouvé dans la grille ou non.
 */

#pragma once

#include <string>
#include "Drawable.h"

class Word : public Drawable {
private:
    // Indique si le mot a été trouvé dans la grille.
    // Si c'est le cas, il apparaîtra barré et en noir.
    // Sinon, il apparaîtra en rouge.
    bool _isFound;

    // Le texte utilisé pour afficher le mot à l'écran.
    sf::Text _text;
public:
    Word();
    Word(const std::string& str);

    bool operator==(const std::string& str) const;

    void setIsFound(bool isFound);
    bool getIsFound() const;

    // Retourne le mot sous forme de chaîne de caractères.
    std::string getString() const;

    // Retourne le mot modifié pour sa recherche dans la grille.
    // Cela implique le retrait de certains caractères.
    std::string getSearchString() const;

    int getX() const override;
    int getY() const override;
    int getWidth() const override;
    int getHeight() const override;
    void setPosition(int x, int y) override;

    void update(const UserInput& userInput) override;
    void render(sf::RenderWindow& window) override;
};