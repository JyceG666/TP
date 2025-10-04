/*
 * La classe `WordSearch` représente la classe principale du programme.
 * Elle contient la grille et les mots, gère l'affichage de la fenêtre et
 * la détection des événements, ainsi que la boucle principale du jeu.
 */

#pragma once

#include <SFML/Graphics.hpp>
#include "string"
#include "vecteur.h"
#include "matrix.h"
#include "MatrixPosition.h"
#include "Drawable.h"
#include "Letter.h"
#include "Word.h"
#include "LoadButton.h"
#include "LoadDialog.h"
#include "ResetButton.h"
#include "SolveButton.h"

/*
 * Énumération permettant de représenter une direction de recherche dans la matrice.
 */
enum class Direction {
    NORTH,
    NORTHEAST,
    EAST,
    SOUTHEAST,
    SOUTH,
    SOUTHWEST,
    WEST,
    NORTHWEST
};

class WordSearch {
private:
    // Indique si le jeu a été complété, c'est-à-dire que tous les mots
    // ont été trouvés et qu'aucune lettre superflue n'a été sélectionnée.
    bool _isCompleted;

    // Indique si des lettres superflues ont été sélectionnées.
    bool _extraLetters;

    // Contient la grille de mots cachés.
    matrix<Letter> _grid;

    // Contient les mots à trouver dans la grille.
    vecteur<Word> _words;

    // Les boutons présents dans le haut de l'interface.
    LoadButton _loadButton;
    ResetButton _resetButton;
    SolveButton _solveButton;

    // La boîte de dialogue qui s'affiche lorsqu'on
    // clique sur le bouton « Charger ».
    LoadDialog _loadDialog;

    // Le texte SFML utilisé pour afficher le titre de la grille de mots cachés.
    // Il prend sa valeur dans le `name` de la matrice.
    sf::Text _title;

    // Le texte SFML utilisé pour afficher le message indiquant que le jeu est complété
    // ou que des lettres ont été sélectionnées en trop.
    sf::Text _validationText;

    // Vecteur de pointeurs d'objets Drawable. Contient les adresses de tous les
    // objets Drawable devant être affichés à l'écran.
    vecteur<Drawable*> _drawables;

    // Fenêtre SFML.
    sf::RenderWindow _window;

    // Met à jour le texte affiché en fonction de l'état du jeu, soit
    // "Jeu complété!", "Lettres en trop!" ou une chaîne vide.
    void updateValidationText();

    // Efface le contenu des vecteurs et de la matrice, puis ré-insère
    // les boutons dans le vecteur des drawables.
    void clear();

    // Met à jour l'état des objets du jeu à chaque frame.
    void update();

    // Redessine l'écran à chaque frame.
    void render();

    // Recherche une chaîne de caractères dans la grille à partir d'une position donnée et dans une direction donnée.
    // Retourne un vecteur de positions contenant les coordonnées des lettres de la chaîne dans la grille
    // si celle-ci est trouvée,
    vecteur<MatrixPosition> search(std::string searchString, int rowNumber, int colNumber, Direction direction);

    // Recherche un mot dans la grille à partir d'une position donnée, dans toutes les directions possibles.
    // Retourne un vecteur de positions contenant les coordonnées des lettres du mot dans la grille si
    // celui-ci est trouvé,
    vecteur<MatrixPosition> lookForWord(Word& word, int rowNumber, int colNumber);

    // Recherche un mot dans toute la grille, dans toutes les directions possibles.
    // Retourne un vecteur de positions contenant les coordonnées des lettres du mot dans la grille si
    // celui-ci est trouvé,
    vecteur<MatrixPosition> lookForWord(Word& word);

    // Vérifie quels mots ont été trouvés dans la grille et met à jour leurs états en conséquence.
    // Met aussi à jour _isCompleted et _extraLetters.
    void validate();


public:
    WordSearch();

    // Initialise le jeu et gère sa boucle principale.
    void play();

    // Affiche la boîte de dialogue permettant d'entrer le nom du fichier à charger.
    void showLoadDialog();

    // Réinitialise le jeu en désélectionnant toutes les lettres et les mots.
    void reset();

    // Charge une grille et une liste de mots à partir d'un fichier.
    void load(const std::string& fileName);

    // Solutionne le jeu en trouvant tous les mots dans la grille.
    void solve();
};