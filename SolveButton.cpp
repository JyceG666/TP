#include "SolveButton.h"
#include "WordSearch.h"

SolveButton::SolveButton(WordSearch* wordSearch) : Button("Solutionner") {
    _wordSearch = wordSearch;
}

void SolveButton::onClick() {
    _wordSearch->solve();
}
