/*
 * La classe abstraite `Button` représente un bouton cliquable dans l'interface graphique.
 * Il faut hériter de cette classe et implémenter la méthode `onClick()` dans la classe fille
 * pour définir le comportement du bouton lorsqu'il est cliqué.
 */

#pragma once

#include <SFML/Graphics.hpp>
#include "Drawable.h"

/*
 La classe `Button` contient un pointeur de `WordSearch`.
 On ne peut cependant pas inclure `WordSearch` ici, car cela causerait
 une dépendance circulaire puisque `WordSearch.h` inclut des boutons.

 On utilise donc une "forward declaration" pour indiquer au compilateur
 que `WordSearch` est une classe qui existe et dont il pourra trouver la
 définition plus tard.

 Le pointeur de `WordSearch` est utilisé par les classes filles afin d'appeler
 la bonne méthode de `WordSearch` lorsque le bouton est cliqué.
 */
class WordSearch;

class Button : public Drawable {
protected:
    WordSearch* _wordSearch;
    sf::Text _text;
    sf::RectangleShape _rectangle;

    void updateSize();

    virtual void onClick() = 0;
public:
    Button();
    Button(const sf::String &text);

    void setText(const sf::String &text);

    void setPosition(int x, int y) override;
    int getX() const override;
    int getY() const override;
    int getWidth() const override;
    int getHeight() const override;

    void update(const UserInput &userInput) override;
    void render(sf::RenderWindow &window) override;
};