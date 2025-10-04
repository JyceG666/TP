#include "Letter.h"
#include "Assets.h"

#define SQUARE_SIDE 30
#define FONT_SIZE 24

// À MODIFIER
/*
 * Ajoutez le code nécessaire pour initialiser correctement _rectangle et _text
 * afin de donner l'aspect visuel voulu à la lettre.
 */
Letter::Letter(char character) :
    _text(Assets::getInstance().getFont(), std::string(1, character), FONT_SIZE)
{
    _text.setPosition(sf::Vector2f(0, 0));
    _rectangle.setPosition(sf::Vector2f(0.f, 0.f));
    _character = character;
    _isSelected = false;
}

Letter::Letter() : Letter(' ') {

}

bool Letter::isSelected() const {
    return _isSelected;
}

char Letter::getCharacter() const {
    return _character;
}

void Letter::setIsSelected(bool selected) {
    _isSelected = selected;
}

// À MODIFIER
/*
 * Complétez cette méthode pour positionner correctement le rectangle et le texte
 * de la lettre.
 */
void Letter::setPosition(int x, int y) {
    _rectangle.setPosition(sf::Vector2f(x, y));
    _text.setPosition(sf::Vector2f(x, y));
}

// À MODIFIER
/* Compléter l'accesseur. */
int Letter::getX() const {
    return _text.getPosition().x;
}

// À MODIFIER
/* Compléter l'accesseur. */
int Letter::getY() const {
    return _text.getPosition().y;
}

// À MODIFIER
/* Compléter l'accesseur. */      //Mais il n'existe pas de widht ou de height !! Comment créer ça ??
int Letter::getWidth() const {
    return _rectangle.getPosition().x;
}

// À MODIFIER
/* Compléter l'accesseur. */
int Letter::getHeight() const {
    return _rectangle.getPosition().y;
}

// À MODIFIER
/* Cette méthode doit lire un caractère et l'insérer dans _character.
/* Elle doit aussi mettre à jour le contenu de _text. */
std::istream& Letter::read(std::istream& in) {
    in >> _character;
    _text.setString(_character);    
    return in;
}

// À MODIFIER
/* Cette méthode est appelée à chaque frame du jeu.
 * Lors d'un clic sur la lettre, celle-ci doit devenir
 * sélectionnée si elle ne l'était pas, ou désélectionnée
 * si elle l'était. La couleur de fond de la lettre doit
 * aussi changer.
 */
void Letter::update(const UserInput& userInput) {
    if (userInput.getMouseClicked()==true)
    {
        _text.setFillColor(sf::Color(0, 0, 0, 255));
            
    }
    else if (userInput.getMouseClicked()==false)
    {
        _text.setFillColor(sf::Color(0, 0, 10, 255));
        
    }    
}

// À MODIFIER
/* Cette méthode dessine le rectangle et le texte à l'écran. */
void Letter::render(sf::RenderWindow& window) {
    std::cout << _character;            //Mais comment on affiche ça ?!?!?! Je comrpends rien !!
    window.draw(_text);                 
    window.draw(_rectangle);
    window.display();
}

std::istream& operator>>(std::istream& in, Letter& letter) {
    return letter.read(in);
}
