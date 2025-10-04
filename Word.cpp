#include "Word.h"
#include "Assets.h"

#define FONT_SIZE 18

Word::Word(const std::string& str) :
    _text(Assets::getInstance().getFont(), str, FONT_SIZE)
{
    _isFound = false;
    _text.setFillColor(sf::Color::Red);
    setPosition(0, 0);
}

Word::Word() : Word("") {}

bool Word::operator==(const std::string& str) const {
    return str == _text.getString();
}

// À MODIFIER
/*
 * Si le mot est trouvé, il doit apparaître barré et en noir.
 * Sinon, il doit apparaître en rouge.
 */
void Word::setIsFound(bool isFound) {
    _isFound = isFound;
    if (_isFound==true)
    {
        _text.setStyle(sf::Text::Bold | sf::Text::Underlined);
    }
    else {
        _text.setFillColor(sf::Color::Red);
    }
}

bool Word::getIsFound() const {
    return _isFound;
}

// À MODIFIER
/*
 * Doit retourner le texte du mot tel qu'il s'affichera dans la liste des mots à trouver.
 */
std::string Word::getString() const {
    return _text.getString();
}

// À MODIFIER
/*
 * Doit retourner le texte du mot, modifié au besoin pour sa recherche dans la grille. Cela
 * implique le retrait de certains caractères. Faire l'essai des différentes grilles fournies pour
 * voir toutes les possibilités.
 */
std::string Word::getSearchString() const {
    return "?";
}

// À MODIFIER
/* Change la position du mot à l'écran. */
void Word::setPosition(int x, int y) {
    _text.setPosition(sf::Vector2f(x, y));
}

// À MODIFIER
/* Compléter l'accesseur. */
int Word::getX() const {
    return (_text.getPosition().x);
}

// À MODIFIER
/* Compléter l'accesseur. */
int Word::getY() const {
    return (_text.getPosition().y);
}

// À MODIFIER
/* Compléter l'accesseur. */
int Word::getWidth() const {
    return  0;
}

int Word::getHeight() const {
    return 0;
}

void Word::update(const UserInput& userInput) {
    // Rien à faire ici car il n'y a pas d'interaction possible avec un mot.
}

// À MODIFIER
/* Dessiner le mot à l'écran. */
void Word::render(sf::RenderWindow& window) {
    window.display();
}
