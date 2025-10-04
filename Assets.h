/*
 * La classe `Assets` est un singleton permettant de stocker les ressources (polices, textures, etc.) utilisées par le jeu.
 * Un singleton est une classe dont une seule instance peut exister. Son constructeur est privé afin d'empêcher
 * la création de nouvelles instances de cette classe. On accède à l'instance unique avec la syntaxe `Assets:getInstance()`,
 * qui utilise une méthode statique, c'est-à-dire une méthode appelée sur la classe directement et non sur une instance.
 *
 * Pour l'instant, cette classe ne gère qu'une seule ressource : une police de caractères. Dans un jeu plus complexe,
 * on pourrait ajouter d'autres attributs et accesseurs (`getters`) pour accéder à des textures, des sons, etc.
 */

#pragma once

#include <SFML/Graphics.hpp>

class Assets {
private:
    Assets();
    sf::Font _font;
public:
    Assets(const Assets&) = delete;

    static const Assets& getInstance();

    const sf::Font& getFont() const;
};
