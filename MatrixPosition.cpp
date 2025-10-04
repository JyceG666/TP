#include "MatrixPosition.h"

MatrixPosition::MatrixPosition() {
    _row = 0;
    _col = 0;
}

MatrixPosition::MatrixPosition(int row, int col) {
    _row = row;
    _col = col;
}

int MatrixPosition::row() const {
    return _row;
}

int MatrixPosition::col() const {
    return _col;
}

void MatrixPosition::setRow(int rowNumber) {
    _row = rowNumber;
}

void MatrixPosition::setCol(int colNumber) {
    _col = colNumber;
}
