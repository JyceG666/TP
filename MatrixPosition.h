/*
 * La classe `MatrixPosition` permet de représenter une position dans une matrice.
 */

#pragma once

class MatrixPosition {
    int _row;
    int _col;
public:
    MatrixPosition();
    MatrixPosition(int row, int col);
    int row() const;
    int col() const;
    void setRow(int rowNumber);
    void setCol(int colNumber);
};