[![Review Assignment Due Date](https://classroom.github.com/assets/deadline-readme-button-22041afd0340ce965d47ae6ef1cefeee28c7c493a6346c4f15d667ab976d596c.svg)](https://classroom.github.com/a/Euwa0M2N)
# Travail pratique - Mots Cachés

![Aperçu du Travail pratique](readme_assets/mots_caches.png)

## Consignes générales

* Ce travail pratique doit être réalisé seul ou en équipe de deux.
* Vous disposez de trois cours pour compléter le travail.
* Les deux membres de l'équipe doivent avoir complété et fait valider leur **Laboratoire 4** avant de commencer ce travail pratique.
* Vos fichiers finaux doivent être poussés sur la branche `main` de votre dépôt GitHub avant la date limite de remise.
* Utilisez des **branches** et des ***pull requests*** afin de travailler efficacement en équipe.
* Faites souvent des ***commits*** avec des messages clairs pour être en mesure de revenir à une version antérieure au besoin.
* **L'utilisation de code généré par l'intelligence artificielle est strictement interdite et entraînera la note de zéro.**

## Tâche à accomplir

L'objectif de ce travail est de mettre en pratique l'utilisation des deux premières structures de données que vous avez implémentées dans le cadre du cours, soit le **vecteur** et la **matrice dynamique**. À cet effet, vous compléterez le développement d'un jeu de mots cachés en C++ à l'aide de la bibliothèque SFML.

Dans le dossier `resultat_attendu` à la racine de ce dépôt, vous trouverez une version exécutable du jeu à reproduire (`MotsCaches.exe`). Vous devez vous assurer que votre version finale du jeu soit aussi proche que possible de cette version de référence.

Vous trouverez également cinq fichiers `.txt` contenant des grilles de mots cachés pouvant être utilisées dans le jeu. Votre programme devra fonctionner correctement avec chacun de ces fichiers.

### Fonctionnement du jeu

Prenez le temps de faire un essai complet du programme exécutable fourni dans le dossier `resultat_attendu`. Voici un résumé de son fonctionnement:

* Le bouton `Charger` permet de charger une grille de mots cachés à partir d'un fichier texte. Le joueur doit taper le nom d'un fichier (par exemple `1.txt`) situé dans le même répertoire que le programme.
* Une fois qu'un fichier est chargé, la grille de mots cachés, son titre, de même que la liste de mots à trouver s'affichent à l'écran.
* Le joueur peut sélectionner des lettres individuelles dans la grille en cliquant sur les cases correspondantes. Il peut aussi les désélectionner en cliquant à nouveau dessus.
* Lorsque toutes les lettres d'un mot sont sélectionnées, le mot correspondant est automatiquement barré dans la liste de mots à trouver.
* Lorsque le joueur a trouvé tous les mots et qu'aucune lettre de trop n'a été sélectionnée, le message « Jeu complété! » s'affiche en vert au-dessus de la grille. Si des lettres en trop ont été sélectionnées, c'est plutôt le message « Lettres en trop! » qui s'affiche, en rouge.
* Le bouton `Réinitialiser` permet de déselectionner toutes les lettres et de recommencer la partie, mais sans devoir recharger la grille.
* Le bouton `Solutionner` permet de trouver automatiquement tous les mots de la liste dans la grille.

### Implémentation

Une partie du code du programme est déjà fournie dans le projet de départ. Voici les modifications que vous devez apporter:

* Vous devez remplacer le contenu des fichiers `matrix.h` et `vecteur.h` avec ceux de vos laboratoires 3 et 4 respectivement.
* Ensuite, vous devez compléter **UNIQUEMENT** le code des fichiers `Letter.cpp`, `Word.cpp` et `WordSearch.cpp`.
* Dans chacun des fichiers à compléter, vous devez modifier **UNIQUEMENT** les méthodes marquées par le commentaire `// À MODIFIER`. Au-dessus de chacune de ces méthodes se trouve un commentaire décrivant les modifications à apporter.
* Vous ne devez en aucun cas modifier les signatures des méthodes, ni ajouter de nouvelles méthodes ou de nouveaux attributs, ni modifier le code des autres méthodes ou des autres fichiers.

Lisez bien les commentaires dans chacun des fichiers du programme, ils vous fourniront des informations essentielles sur l'architecture du code.

La classe `WordSearch` est la classe principale du programme. Elle contient une matrice dynamique de `Letter` représentant la grille de lettres, ainsi qu'un vecteur de `Word` représentant la liste de mots à trouver. Elle gère également la boucle principale du jeu.

Dans le projet de départ, les trois boutons (`Charger`, `Réinitialiser` et `Solutionner`) sont déjà implémentés (mais pas encore affichés) et un clic sur ceux-ci appelle respectivement les méthodes `showLoadDialog`, `reset` et `solve` de la classe `WordSearch`.

L'algorithme de recherche des mots dans la grille sera réparti entre la méthode `search` et les deux versions de la méthode `lookForWord`. Les détails de l'algorithme seront discutés en classe avec l'enseignant.

#### Format des fichiers texte

Voici un exemple de fichier texte pouvant être chargé dans le jeu:

```
Les Animaux
20 20
ALAVEHCNMXOGKNCMNBGH
SLUMMUZAEHAKHVACHEFW
LSUYDQGSIBERBQUVHYCN
RJERVIKKSZTNVZSCRCSX
KAWRRUWGJAWANIPGQQBL
EWWAPTUWHNIMAOYTEIOR
YRFPOESCZEKCUVNZJWQC
KEPULNNJRNYLBVBEKFIH
KYIUXADTDCEIDQBADBRH
MOPTBDSJCUSKTFTLRMZV
RLHTUYNOTUIWHRCHIENZ
XKMNXSRUODCDHZRSEOQK
MBFAASNUVXHXACOCHONL
VXXHPOISSONLYGCDOIQA
OUWPMAINTYXELJOBAGWG
ECGELZDZGHIXSFDDNIYS
RPJLAPINUEJFQYIFKFYG
PCOEUTPOISEAUCLEXVWF
OUZDRCXWQUUTOCEYXUPS
GIALVQVXFSCCAOEHIGUD
CHIEN
COCHON
LION
BREBIS
GIRAFE
CHAT
POULE
POISSON
ANE
ELEPHANT
VACHE
LAPIN
OISEAU
OURS
SERPENT
CHEVAL
SINGE
COQ
CROCODILE
```

La première ligne du fichier texte contient le titre de la grille de mots cachés.

À la deuxième ligne, on trouve les dimensions de la grille: le premier nombre correspond au nombre de lignes, et le deuxième au nombre de colonnes.

Finalement, sous la grille, on trouve la liste de mots à trouver. Il y a un mot par ligne. Ils peuvent contenir des espaces.

#### Vecteur de pointeurs et polymorphisme

> Pour bien comprendre ce qui suit, il faut avoir pris connaissance du code du projet de départ.

Nous n'en avons pas beaucoup parlé en classe, mais une des nouvelles possibilités offertes par les pointeurs est une plus grande utilisation du **polymorphisme**. En effet, en utilisant des pointeurs vers une classe mère, on peut stocker dans une même structure de données des objets de différentes classes filles, ce qui permet par exemple d'itérer sur un vecteur d'objets de types différents et d'appeler des méthodes virtuelles qui sont redéfinies dans chacune des classes filles. Dans notre cas, cela peut être particulièrement utile pour la mise à jour (`update`) et le rendu (`render`) des objets du jeu à chaque *frame*.

Ainsi, la classe `WordSearch` contient un vecteur de pointeurs de la classe abstraite `Drawable`. Ce vecteur ne contiendra pas directement ces objets. Certains d'entre eux seront même gérés par d'autres conteneurs. Par exemple, la matrice dynamique de `Letter` contiendra les objets `Letter`, mais le vecteur de pointeurs contiendra également les adresses de toutes les `Letter`, en plus des autres objets héritant de `Drawable` (comme les boutons, les objets `Word`, etc).

L'intérêt est de simplifier grandement l'implémentation des méthodes `update` et `render` de la classe `WordSearch`, qui n'auront qu'à itérer sur ce vecteur et appeler les méthodes `update` et `render` de chaque objet, sans se soucier de leur type exact. La virtualité de ces méthodes nous assure que la bonne version de la méthode sera appelée pour chaque objet, selon son type réel. Ainsi, pour afficher un nouvel objet à l'écran, il suffira d'ajouter son adresse au vecteur de pointeurs. Pratique, non?

> **ATTENTION**: Il ne faut pas faire de `delete` sur les pointeurs contenus dans le vecteur de `Drawable*`, car ils ne sont pas propriétaires des objets qu'ils pointent. Ceux-ci sont gérés par d'autres objets qui sont responsables de leur destruction.

## Critères d'évaluation

Les critères d'évaluation sont les suivants:

* Complétude et fonctionnement correct des méthodes (60%)
* Reproduction fidèle de l'interface du résultat attendu (20%)
* Simplicité, efficacité du code et respect des bonnes pratiques de programmation (20%)

Un programme qui ne compile pas ne pourra obtenir une note supérieure à 50%.
