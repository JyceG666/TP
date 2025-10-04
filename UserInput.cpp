#include "UserInput.h"

UserInput::UserInput() {
    _mouseClicked = false;
    _mousePosition = sf::Vector2i(0, 0);
    _textEntered = "";
}

void UserInput::setMouseClicked(bool clicked) {
    _mouseClicked = clicked;
}

bool UserInput::getMouseClicked() const {
    return _mouseClicked;
}

void UserInput::setMousePosition(const sf::Vector2i& position) {
    _mousePosition = position;
}

sf::Vector2i UserInput::getMousePosition() const {
    return _mousePosition;
}

void UserInput::setTextEntered(sf::String textEntered) {
    _textEntered = textEntered;
}

sf::String UserInput::getTextEntered() const {
    return _textEntered;
}

void UserInput::setKeyPressed(sf::Keyboard::Key key) {
    _keyPressed = key;
}

sf::Keyboard::Key UserInput::getKeyPressed() const {
    return _keyPressed;
}
