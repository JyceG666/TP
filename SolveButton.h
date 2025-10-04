/*
 * Bouton permettant de solutionner la grille de mots cachés.
 * Appelle la méthode `solve` de `WordSearch` lorsque cliqué.
 */


#pragma once
#include "Button.h"

class SolveButton : public Button {
private:
    void onClick() override;
public:
    SolveButton(WordSearch* ws);
};