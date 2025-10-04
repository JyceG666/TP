#include "LoadDialog.h"
#include "Assets.h"

#define WIDTH 600
#define HEIGHT 50
#define FONT_SIZE 24

LoadDialog::LoadDialog() :
    _label(
        Assets::getInstance().getFont(),
        "Nom du fichier: ",
        FONT_SIZE
    )
{
    setPosition(0, 0);
    _rectangle.setSize(sf::Vector2f(WIDTH, HEIGHT));
    _rectangle.setFillColor(sf::Color::Black);
    _label.setFillColor(sf::Color::Red);
    _textInput.setFontSize(FONT_SIZE);
    _textInput.setColor(sf::Color::Red);
    _textInput.setMaxTextLength(25);
    _isVisible = false;
}

void LoadDialog::setPosition(int x, int y) {
    _rectangle.setPosition(sf::Vector2f(x, y));
    _label.setPosition(sf::Vector2f(
        x + 20,
        y + (HEIGHT - FONT_SIZE) / 2
    ));
    _textInput.setPosition(
        x + 10 + _label.getGlobalBounds().size.x,
        y + (HEIGHT - FONT_SIZE) / 2
    );
}

int LoadDialog::getX() const {
    return _rectangle.getPosition().x;
}

int LoadDialog::getY() const {
    return _rectangle.getPosition().y;
}

int LoadDialog::getWidth() const {
    return WIDTH;
}

int LoadDialog::getHeight() const {
    return HEIGHT;
}

void LoadDialog::show() {
    _isVisible = true;
}

void LoadDialog::hide() {
    _isVisible = false;
}

bool LoadDialog::isVisible() const {
    return _isVisible;
}

std::string LoadDialog::getInputText() const {
    return _textInput.getText();
}

void LoadDialog::update(const UserInput& userInput) {
    if (!_isVisible) {
        return;
    }

    if (userInput.getKeyPressed() == sf::Keyboard::Key::Enter) {
        hide();
    } else {
        _textInput.update(userInput);
    }
}

void LoadDialog::render(sf::RenderWindow& window) {
    if (!_isVisible) {
        return;
    }

    window.draw(_rectangle);
    window.draw(_label);
    _textInput.render(window);
}
