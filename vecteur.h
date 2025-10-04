// Remplacer le contenu de ce fichier par votre classe vecteur.
#pragma once
#include <ostream>
#include <cassert>
#include "assert.h"

template<class TYPE>
class vecteur {
private:
	TYPE* _tab;
	int _dim = 0;

public:
	vecteur();
	vecteur(const int& dim);
	~vecteur();

	vecteur(const vecteur& vecteur);
	std::ostream& print(std::ostream& output)const;
	void push_back(const TYPE& nb);
	int size()const;
	void resize(int dim);
	void clear();
	TYPE& at(int index);
	TYPE& operator[](int index);
	const TYPE& operator[](int index) const {return at(index);};
	vecteur& operator=(const vecteur& ad);
	bool operator==(const vecteur& ad);
	vecteur& operator+(vecteur& autre);
	const vecteur& operator+=(const vecteur& ad);
	template<class T>
	friend void swap(vecteur& lambda, vecteur& beta);
	void reverse(int pos = 0);
	void reverseRecursive(int pos);

};
template<class TYPE>
std::ostream& operator<<(std::ostream& sortie, const vecteur<TYPE>& vecteur);

template<class TYPE>
vecteur<TYPE>::vecteur() {
	_dim = 0;
	_tab = nullptr;

}

template<class TYPE>
vecteur<TYPE>::vecteur(const int& dim) {
	assert(dim >= 0);
	_dim = dim;
	_tab = nullptr;
	_tab = new TYPE[_dim];
}

template<class TYPE>
vecteur<TYPE>::~vecteur() {
	delete[] _tab;
	_dim = 0;
	_tab = nullptr;
}

template<class TYPE>
vecteur<TYPE>::vecteur(const vecteur& vecteur)
{
	_dim = vecteur._dim;
	_tab = new TYPE[_dim];
	for (int i = 0; i < _dim; i++)
	{
		_tab[i] = vecteur._tab[i];
	}
}
template<class TYPE>
inline std::ostream& vecteur<TYPE>::print(std::ostream& output) const
{
	for (int i = 0; i < _dim; i++)
	{
		output << _tab[i];
	}
	return output;
}

template<class TYPE>
void vecteur<TYPE>::push_back(const TYPE& nb)
{
	TYPE* nouveau = new TYPE[_dim + 1];
	for (int i = 0; i < _dim; i++)
	{
		nouveau[i] = _tab[i];
	}
	nouveau[_dim] = nb;
	delete[] _tab;
	_tab = nouveau;
	_dim++;
}
template<class TYPE>
int vecteur<TYPE>::size()const
{
	return _dim;
}
template<class TYPE>
void vecteur<TYPE>::resize(int dim)
{
	assert(dim >= 0);
	TYPE* nouveau = new TYPE[dim];
	int limite = (dim < _dim) ? dim : _dim;
	for (int i = 0; i < limite; i++)
	{
		nouveau[i] = _tab[i];
	}
	for (int i = limite; i < dim; i++)
	{
		nouveau[i] = TYPE();
	}
	delete[] _tab;
	_tab = nouveau;
	_dim = dim;
}
template<class TYPE>
void vecteur<TYPE>::clear()
{
	delete[] _tab;
	_dim = 0;
	_tab = nullptr;
}
template<class TYPE>
TYPE& vecteur<TYPE>::at(int index)
{
	assert(index >= 0 && index < _dim);
	return _tab[index];
}

template<class TYPE>
inline TYPE& vecteur<TYPE>::operator[](int index)
{
	return at(index);
}
template<class TYPE>
vecteur<TYPE>& vecteur<TYPE>::operator=(const vecteur& ad)
{
	if (this != &ad)
	{
		delete[] _tab;
		_dim = ad._dim; _tab = new TYPE[_dim];
		for (int i = 0; i < _dim; i++)
		{
			_tab[i] = ad._tab[i];
		}
	}
	return *this;
}
template<class TYPE>
inline bool vecteur<TYPE>::operator==(const vecteur& ad)
{
	if (_dim != ad._dim)
	{
		return false;
	}
	else
	{
		for (size_t i = 0; i < ad._dim; i++)
		{
			_tab[i] = ad._tab[i];
			if (_tab[i] != ad._tab[i]) {
				return false;
			}
		}
		return true;
	}
}

template<class TYPE>
inline vecteur<TYPE>& vecteur<TYPE>::operator+(vecteur& autre)
{
	vecteur resultat(*this);

	for (int i = 0; i < _dim; i++)
	{
		resultat._tab[i] += autre._tab[i];
	}
	return resultat;
}

template<class TYPE>
const vecteur<TYPE>& vecteur<TYPE>::operator+=(const vecteur& ad)
{
	for (int i = 0; i < ad._dim; i++)
	{
		_tab[i] + ad._tab[i];
	}
	return *this;
}
template<class TYPE>
void vecteur<TYPE>::reverse(int pos)
{
	if (pos < _dim / 2)
	{
		pos.swap(_tab[pos], _tab[_dim - pos - 1]);
		reverse(pos + 1);
	}
}

template<class TYPE>
void vecteur<TYPE>::reverseRecursive(int pos)
{//Donc il faut que j'appel reverse sur la classe elle même dans cette méthode, dans un nombre de pos fois. Et la syntaxe c'est quoi ? 
	vecteur v;
	while (/*un truc*/ _dim < pos)
	{
		v.reverse(pos);
	}

}
template<class T>
inline void swap(vecteur<T>& lambda, vecteur<T>& beta)
{
	vecteur tableauTemp;
	tableauTemp = lambda;
	lambda = beta;
	beta = tableauTemp;
}

template<class TYPE>
inline std::ostream& operator<<(std::ostream& sortie, const vecteur<TYPE>& vecteur)
{
	return (vecteur.print(sortie));
}