#include <iostream>
#include <fstream>
#include<Windows.h>
#include "WordSearch.h"
#include "Assets.h"

#define WINDOW_WIDTH 1280
#define WINDOW_HEIGHT 720
#define TITLE_FONT_SIZE 28
#define VALIDATION_TEXT_FONT_SIZE 24

using namespace std;

WordSearch::WordSearch() :
   
    _loadButton(this),
    _solveButton(this),
    _resetButton(this),
    _title(Assets::getInstance().getFont(), "", TITLE_FONT_SIZE),
    _validationText(Assets::getInstance().getFont(), "", VALIDATION_TEXT_FONT_SIZE)
{
    _loadButton.setPosition(
        (WINDOW_WIDTH - _resetButton.getWidth()) / 2
            - _loadButton.getWidth()
            - 20,
        10
    );
    _resetButton.setPosition(
        (WINDOW_WIDTH - _resetButton.getWidth()) / 2,
        10
    );
    _solveButton.setPosition(
        (WINDOW_WIDTH + _resetButton.getWidth()) / 2 + 20,
        10
    );
    _loadDialog.setPosition(
        (WINDOW_WIDTH - _loadDialog.getWidth()) / 2,
        (WINDOW_HEIGHT - _loadDialog.getHeight()) / 2
    );
    _title.setFillColor(sf::Color::Black);
    _title.setStyle(sf::Text::Bold);
    _validationText.setStyle(sf::Text::Bold);
    
 
    _isCompleted = _extraLetters = false;
}

// Initialise le jeu et gère sa boucle principale.
void WordSearch::play() {
    _window = sf::RenderWindow(sf::VideoMode({ WINDOW_WIDTH, WINDOW_HEIGHT }), "Mots Cach\xE9s");
    _window.setFramerateLimit(60);
    
    clear();
    while (_window.isOpen())
    {
        update();
        render();
    }
}

// Met à jour le texte affiché en fonction de l'état du jeu, soit
// "Jeu complété!", "Lettres en trop!" ou une chaîne vide.
void WordSearch::updateValidationText() {
    if (_isCompleted) {
        _validationText.setString(L"Jeu compl\xE9t\xE9!");
        _validationText.setFillColor(sf::Color(0, 100, 0));
    } else if (_extraLetters) {
        _validationText.setString(L"Lettres en trop!");
        _validationText.setFillColor(sf::Color::Red);
    } else {
        _validationText.setString("");
    }
    _validationText.setPosition(sf::Vector2f(
        (WINDOW_WIDTH / 2 - _validationText.getGlobalBounds().size.x) / 2,
        20
    ));
}

// Méthode appelée lors d'un clic sur le bouton « Charger ».
void WordSearch::showLoadDialog() {
    _loadDialog.show();
}

// À MODIFIER
/*
 * Cette méthode doit:
 * - Remplacer le titre affiché à l'écran par une chaîne vide
 * - Remplacer le texte de _validationText par une chaîne vide
 * - Vider la grille de jeu
 * - Vider le vecteur de mots
 * - Vider le vecteur de drawables
 * - Ré-insérer les adresses des trois boutons dans le vecteur de drawables
 * - Réinitialiser _isCompleted et _extraLetters
 */
void WordSearch::clear() {
    _title.setString(" ");
    _validationText.setString("  ");
    _grid.clear();
    _words.clear();
    _drawables.clear();
    _drawables.push_back(&_loadButton);
    _drawables.push_back(&_resetButton);
    _drawables.push_back(&_solveButton);
    _loadButton.setPosition(
        (WINDOW_WIDTH - _resetButton.getWidth()) / 2
        - _loadButton.getWidth()
        - 20,
        10
    );
    _resetButton.setPosition(
        (WINDOW_WIDTH - _resetButton.getWidth()) / 2,
        10
    );
    _solveButton.setPosition(
        (WINDOW_WIDTH + _resetButton.getWidth()) / 2 + 20,
        10
    );
    _loadDialog.setPosition(
        (WINDOW_WIDTH - _loadDialog.getWidth()) / 2,
        (WINDOW_HEIGHT - _loadDialog.getHeight()) / 2
    );
    _isCompleted = false;
    _extraLetters = false;
}

// À MODIFIER
/*
 * Cette méthode est appelée à chaque frame, détecte les événements
 * et met à jour l'état des objets du jeu.
 * Faites seulement l'ajout indiqué par un commentaire dans
 * le code de la méthode.
 */
void WordSearch::update() {
    UserInput userInput;

    while (const std::optional event = _window.pollEvent())
    {
        if (event->is<sf::Event::Closed>()) {
            _window.close();
        }
        if (event->is<sf::Event::MouseButtonPressed>()) {
            userInput.setMouseClicked(true);
        }
        if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
            userInput.setKeyPressed(keyPressed->code);
        }
        if (const auto* textEntered = event->getIf<sf::Event::TextEntered>()) {
            userInput.setTextEntered(textEntered->unicode);
        }
    }
    userInput.setMousePosition(sf::Mouse::getPosition(_window));

    if (_loadDialog.isVisible()) {
        _loadDialog.update(userInput);
        if (!_loadDialog.isVisible()) {
            const std::string fileName = _loadDialog.getInputText();
            if (!fileName.empty()) {
                load(fileName);
            }
        }
    } else {
        // Appeler la méthode `update` sur tous les objets du vecteur _drawables.
       
        for (int i = 0; i < _drawables.size(); i++)
        {
            _drawables[i]->update(userInput);
        }
    }

    if (_words.size() > 0) {
        validate();
    }
    updateValidationText();
}

// À MODIFIER
/*
 * Cette méthode est appelée à chaque frame. ELle redessine tout le contenu de l'écran.
 * Faites seulement l'ajout indiqué par un commentaire dans le code.
 */
void WordSearch::render() {
    _window.clear(sf::Color::White);
    // Appeler la méthode `render` sur tous les objets du vecteur `_drawables`.
    for (int i = 0; i < _drawables.size(); i++)
    {
        _drawables[i]->render(_window);
    }   
    _window.draw(_title);
    _window.draw(_validationText);
    if (_loadDialog.isVisible()) {
        _loadDialog.render(_window);
    }
    
    
    _window.display();
}

// À MODIFIER
/*
 * Cette méthode est appelée lors d'un clic sur le bouton « Réinitialiser ».
 * Elle doit désélectionner toutes les lettres de la grille et marquer
 * tous les mots comme non trouvés. Elle doit aussi réinitialiser
 * _isCompleted et _extraLetters.
 */
void WordSearch::reset() {
    _grid.clear();            //Encore une fois je ne sais pas ce que je fais. Je reset tout comme demandé, enfin je crois...
    _words.clear();
    _isCompleted=false;
    _extraLetters=false;
}

// À MODIFIER
/*
 * Cette méthode doit lire le fichier dont le nom est passé en paramètre et
 * remplir la grille et le vecteur de mots avec les données qu'il contient.
 * Les adresses des lettres et des mots doivent également être insérées dans le
 * vecteur de drawables. L'affichage du titre de la grille doit aussi être
 * mis à jour.
 *
 * Ensuite, la position en X et Y de chaque objet doit être mise à jour pour reproduire
 * l'affichage attendu. Testez bien les 5 grilles, car l'affichage attendu peut varier
 * selon les dimensions de la grille et le nombre de mots à trouver.
 *
 * Attention: cette méthode ne doit rien dessiner à l'écran! C'est la méthode `render`
 * qui gère l'affichage.
 */
void WordSearch::load(const std::string& fileName) {
    clear();
    int nbRow = 0, nbCol = 0, nbWords = 0;
    std::ifstream file(fileName);
    if (!file.is_open()) {
        std::cout << "Impossible d'ouvrir " << fileName << std::endl;
        return;
    }
  
    std::string gridName;
    std::getline(file, gridName);         
    _title.setString(gridName);

    file >> nbRow >> nbCol;

    if (!file || nbRow <= 0 || nbCol <= 0) {
        std::cerr << "Erreur : dimensions invalides (" << nbRow << ", " << nbCol << ")\n";
        return;
    }
    
    _grid.resize(nbRow, nbCol);
    _grid.setName(fileName);

    for (int i = 0; i < nbRow; i++) {
        for (int j = 0; j < nbCol; j++) {
            char c;
            file >> c;
            _grid.at(i, j) = Letter(c);
        }
    }

    file >> nbWords;
    _words.resize(nbWords);

    for (int i = 0; i < nbWords; i++) {
        std::string word;
        file >> word;
        _words[i] = Word(word);
    }

    _title.setString(_grid.getName());

    _drawables.push_back(&_loadButton);
    _drawables.push_back(&_resetButton);
    _drawables.push_back(&_solveButton);

    for (int i = 0; i < nbRow; i++) {
        for (int j = 0; j < nbCol; j++) {
            _drawables.push_back(&_grid.at(i, j));
        }
    }
    for (int i = 0; i < nbWords; i++) {
        _drawables.push_back(&_words[i]);
    } 
    
}

// À MODIFIER
/*
 * Méthode récursive qui cherche une chaîne de caractères dans la grille à partir de la position donnée
 * et dans la direction donnée. Retourne un vecteur de positions contenant les coordonnées des lettres de
 * la chaîne dans la grille si celle-ci est trouvée.
 */
vecteur<MatrixPosition> WordSearch::search(std::string searchString, int rowNumber, int colNumber, Direction direction) {
    

    return vecteur<MatrixPosition>();           
}

// À MODIFIER
/*
 * Méthode qui cherche un mot dans la grille à partir de la position donnée, dans toutes les directions possibles.
 * Retourne un vecteur de positions contenant les coordonnées des lettres du mot dans la grille si celui-ci est trouvé.
 */
vecteur<MatrixPosition> WordSearch::lookForWord(Word& word, int rowNumber, int colNumber) {
    return vecteur<MatrixPosition>();
}

// À MODIFIER
/*
 * Méthode qui cherche un mot dans toute la grille, dans toutes les directions possibles.
 * Retourne un vecteur de positions contenant les coordonnées des lettres du mot dans la grille si celui-ci est trouvé.
 */
vecteur<MatrixPosition> WordSearch::lookForWord(Word& word) {
    return vecteur<MatrixPosition>();
}

// À MODIFIER
/*
 * Cette méthode est appelée par la méthode `update`, donc à chaque frame.
 * Elle vérifie quels mots ont été trouvés par le joueur dans la grille. Un mot
 * est trouvé si toutes ses lettres sont sélectionnées dans la grille.
 * La méthode met à jour l'état de chaque mot en conséquence.
 * Elle met aussi à jour les attributs _isCompleted et _extraLetters.
 */
void WordSearch::validate() {
    
}

// À MODIFIER
/*
 * Cette méthode est appelée lors d'un clic sur le bouton « Solutionner ».
 * Elle trouve tous les mots dans la grille, sélectionne leurs lettres, et marque
 * les mots comme trouvés.
 */
void WordSearch::solve() {

}