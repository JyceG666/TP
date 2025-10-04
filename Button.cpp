#include "Button.h"
#include "Assets.h"

#define PADDING 6
#define FONT_SIZE 16

Button::Button(const sf::String& text) :
    _text(Assets::getInstance().getFont(), text, FONT_SIZE)
{
    _rectangle.setFillColor(sf::Color(200, 200, 200));
    updateSize();
    _rectangle.setOutlineColor(sf::Color::Black);
    _rectangle.setOutlineThickness(2);
    _text.setFillColor(sf::Color::Black);
    setPosition(0, 0);
}

Button::Button() :
    Button(sf::String("")) {
}

void Button::updateSize() {
    _rectangle.setSize(sf::Vector2f(
        _text.getGlobalBounds().size.x + PADDING * 2,
        FONT_SIZE + PADDING * 2
    ));
}

void Button::setText(const sf::String& text) {
    _text.setString(text);
    updateSize();
}

void Button::setPosition(int x, int y) {
    _rectangle.setPosition(sf::Vector2f(x, y));
    _text.setPosition(sf::Vector2f(x + PADDING, y + PADDING / 2));
}

int Button::getX() const {
    return _rectangle.getPosition().x;
}

int Button::getY() const {
    return _rectangle.getPosition().y;
}

int Button::getWidth() const {
    return _rectangle.getSize().x;
}

int Button::getHeight() const {
    return _rectangle.getSize().y;
}

void Button::update(const UserInput& userInput) {
    if (userInput.getMouseClicked()) {
        if (_rectangle.getGlobalBounds().contains(static_cast<sf::Vector2f>(userInput.getMousePosition()))) {
            onClick();
        }
    }
}

void Button::render(sf::RenderWindow& window) {
    window.draw(_rectangle);
    window.draw(_text);
}
