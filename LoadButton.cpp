#include "LoadButton.h"
#include "WordSearch.h"

LoadButton::LoadButton(WordSearch* wordSearch) : Button("Charger") {
    _wordSearch = wordSearch;
}

void LoadButton::onClick() {
    _wordSearch->showLoadDialog();
}