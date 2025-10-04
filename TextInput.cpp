#include "TextInput.h"

#include <math.h>

#include "Assets.h"

#define DEFAULT_FONT_SIZE 16
#define CURSOR_BLINK_INTERVAL_MS 500
#define BACKSPACE 8

TextInput::TextInput():
    _text(Assets::getInstance().getFont(), "", DEFAULT_FONT_SIZE),
    _cursor(Assets::getInstance().getFont(), "|", DEFAULT_FONT_SIZE)
{
    setPosition(0, 0);
    _text.setFillColor(sf::Color::Black);
    _cursor.setFillColor(sf::Color::Black);
    _maxTextLength = INFINITY;
    _clock.start();
}

void TextInput::setPosition(int x, int y) {
    _text.setPosition(sf::Vector2f(x, y));
    _cursor.setPosition(sf::Vector2f(
        x + _text.getGlobalBounds().size.x,
        y
    ));
}

void TextInput::setMaxTextLength(int length) {
    _maxTextLength = length;
}

void TextInput::setColor(const sf::Color& color) {
    _text.setFillColor(color);
    _cursor.setFillColor(color);
}

void TextInput::setFontSize(int size) {
    _text.setCharacterSize(size);
    _cursor.setCharacterSize(size);
    setPosition(getX(), getY());
}

int TextInput::getX() const {
    return _text.getPosition().x;
}

int TextInput::getY() const {
    return _text.getPosition().y;
}

int TextInput::getWidth() const {
    return _text.getGlobalBounds().size.x + 2 + _cursor.getGlobalBounds().size.x
        + _cursor.getGlobalBounds().size.x;
}

int TextInput::getHeight() const {
    return _text.getGlobalBounds().size.y;
}

std::string TextInput::getText() const {
    return _text.getString();
}

void TextInput::update(const UserInput& userInput) {
    if (userInput.getTextEntered() != "") {
        if (userInput.getTextEntered()[0] == BACKSPACE) {
            if (_text.getString().getSize() > 0) {
                _text.setString(_text.getString().substring(0, _text.getString().getSize() - 1));
                setPosition(getX(), getY());
            }
        }
        else if (_text.getString().getSize() < _maxTextLength) {
            _text.setString(_text.getString() + userInput.getTextEntered());
            setPosition(getX(), getY());
        }
    }
}

void TextInput::render(sf::RenderWindow& window) {
    window.draw(_text);
    if (_clock.getElapsedTime().asMilliseconds() % (CURSOR_BLINK_INTERVAL_MS * 2) < CURSOR_BLINK_INTERVAL_MS) {
        window.draw(_cursor);
    }
}