// Remplacer le contenu de ce fichier par votre classe matrix.
#pragma once
#include <iostream>
#include <cstring>
#include <cassert>

template <class TYPE>
class matrix
{
private:
	char* _name;
	TYPE** _array;
	int _nbRow, _nbCol;

public:
	matrix();
	matrix(const char* name, int line, int col);
	~matrix();

	void clear();
	void clearArray();
	void clearName();

	int nbRow() const;
	int nbCol() const;

	void resize(int nbRow, int nbCol);
	TYPE& at(int nbRow, int nbCol);
	TYPE* operator[](int nbRow);
	void init(const char* name, int nbRow, int nbCol);


	const char* getName() const;
	void setName(const std::string& name);
	void print(std::ostream& output) const;
	void read(std::istream& input);

};

template <class TYPE>
matrix<TYPE>::matrix()
{
	_name = nullptr;
	_array = nullptr;
	_nbCol = 0;
	_nbRow = 0;
}

template <class TYPE>
matrix<TYPE>::matrix(const char* name, int nbRow, int nbCol)
{
	_nbCol = nbCol;
	_nbRow = nbRow;

	if (name) {
		size_t len = strlen(name);
		_name = new char[len + 1];
		strcpy_s(_name, len + 1, name);
	}
	else {
		_name = nullptr;
	}

	_array = new TYPE * [nbRow];
	for (int i = 0; i < nbRow; i++) {
		_array[i] = new TYPE[nbCol]();
	}
}

template <class TYPE>
matrix<TYPE>::~matrix()
{
	clear();
}

template <class TYPE>
void matrix<TYPE>::clear()
{
	clearArray();
	clearName();
}

template <class TYPE>
void matrix<TYPE>::clearArray()
{
	if (_array) {
		for (int i = 0; i < _nbRow; i++) {
			delete[] _array[i];
		}
		delete[] _array;
		_array = nullptr;
	}
}

template <class TYPE>
void matrix<TYPE>::clearName()
{
	delete[] _name;
	_name = nullptr;
}

template <class TYPE>
int matrix<TYPE>::nbRow() const
{
	return _nbRow;
}

template <class TYPE>
int matrix<TYPE>::nbCol() const
{
	return _nbCol;
}

template <class TYPE>
const char* matrix<TYPE>::getName() const
{
	return _name;
}

template <class TYPE>
void matrix<TYPE>::setName(const std::string& name) {
	clearName();
	size_t len = name.size();
	_name = new char[len + 1];
	strcpy_s(_name, len + 1, name.c_str());
}

template <class TYPE>
void matrix<TYPE>::resize(int nbRow, int nbCol)
{
	assert(nbRow > 0 && nbCol > 0);

	TYPE** nouveau = new TYPE * [nbRow];
	for (int i = 0; i < nbRow; i++) {
		nouveau[i] = new TYPE[nbCol]();
	}

	int limiteRow = (nbRow < _nbRow) ? nbRow : _nbRow;
	int limiteCol = (nbCol < _nbCol) ? nbCol : _nbCol;

	for (int i = 0; i < limiteRow; i++) {
		for (int j = 0; j < limiteCol; j++) {
			nouveau[i][j] = _array[i][j];
		}
	}

	clearArray();
	_array = nouveau;
	_nbRow = nbRow;
	_nbCol = nbCol;
}

template <class TYPE>
TYPE& matrix<TYPE>::at(int nbRow, int nbCol)
{
	assert(_array != nullptr && "Pointeur non alloué : erreur mémoire !!");
	assert(nbRow >= 0 && nbRow < _nbRow && "Ligne hors limite du tableau de pointeur !!");
	assert(nbCol >= 0 && nbCol < _nbCol && " Colonnes hors limite du tableau de pointeur !!");
	return _array[nbRow][nbCol];
}

template <class TYPE>
TYPE* matrix<TYPE>::operator[](int nbRow)
{
	assert(_array != nullptr && "Tableau non alloué : erreur mémoire");
	assert(nbRow >= 0 && nbRow < _nbRow && "Ligne hors limite du tableau de pointeur !!");
	return _array[nbRow];
}

template<class TYPE>
inline void matrix<TYPE>::init(const char* name, int nbRow, int nbCol)
{
	clear();

	_nbCol = nbCol;
	_nbRow = nbRow;

	if (name) {
		size_t len = strlen(name);
		_name = new char[len + 1];
		strcpy_s(_name, len + 1, name);
	}
	else {
		_name = nullptr;
	}

	_array = new TYPE * [nbRow];
	for (int i = 0; i < nbRow; i++) {
		_array[i] = new TYPE[nbCol]();
	}
}


template <class TYPE>
void matrix<TYPE>::print(std::ostream& output) const
{
	if (_name) output << _name << std::endl;
	for (int i = 0; i < _nbRow; i++) {
		for (int j = 0; j < _nbCol; j++) {
			output << _array[i][j] << " ";
		}
		output << std::endl;
	}
}

template <class TYPE>
void matrix<TYPE>::read(std::istream& input)
{
	int chiffre = 0;
	int nbRow2, nbCol2;
	input >> nbRow2>>nbCol2;
	resize(nbRow2, nbCol2);
	for (int i = 0; i < nbRow2; i++) {
		for (int j = 0; j < nbCol2; j++) {
			input >> _array[i][j];
		}
	}
}
