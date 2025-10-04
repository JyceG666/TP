#include "ResetButton.h"
#include "WordSearch.h"

ResetButton::ResetButton(WordSearch* wordSearch) : Button("R\xE9initialiser") {
    _wordSearch = wordSearch;
}

void ResetButton::onClick() {
    _wordSearch->reset();
}
