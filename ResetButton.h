/*
 * Bouton permettant de réinitialiser la grille de mots cachés.
 * Appelle la méthode `reset` de `WordSearch` lorsque cliqué.
 */

#pragma once
#include "Button.h"

class ResetButton : public Button {
private:
    void onClick() override;
public:
    ResetButton(WordSearch* ws);
};