/*
 * Bouton qui appelle la méthode `load` de `WordSearch` lorsque cliqué.
 */

#pragma once
#include "Button.h"

class LoadButton : public Button {
private:
    void onClick() override;
public:
    LoadButton(WordSearch* ws);
};