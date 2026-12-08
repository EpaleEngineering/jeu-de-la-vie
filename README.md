# Jeu de la vie

Implémentation en **C++17** du jeu de la vie de John Conway, avec affichage graphique **SFML 3**.
Projet 2 — Programmation orientée objet, CESI.

![Diagramme de classes](diagramme_classes.png)

## Fonctionnalités

- **Grille torique** : les bords opposés se touchent, une figure qui sort à droite revient à gauche.
- **Menu de démarrage** en console :
  - charger une grille depuis un fichier ;
  - créer une grille vide ou aléatoire de la taille voulue (3 à 300 cases de côté) ;
  - choisir les règles de Conway (`B3/S23`) ou des **règles personnalisées** en notation `B…/S…`
    (par exemple HighLife `B36/S23` ou Seeds `B2/S`).
- **Édition à la souris** : cliquer pour inverser une case, glisser pour dessiner ou effacer.
- **Détection de stabilité** : l'évolution s'arrête quand la grille ne change plus.
- **Sauvegarde** de la grille au même format que les fichiers d'entrée.
- **14 tests unitaires** exécutés à chaque compilation.

## Compilation et lancement

### Prérequis

- Un compilateur **C++17** (testé avec MinGW-w64 GCC 13.1 sous Windows)
- **CMake ≥ 3.24**
- **Git**, qui sert à CMake pour télécharger SFML

SFML 3.0.2 n'a pas besoin d'être installée : CMake la télécharge et la compile automatiquement
à la première compilation. Celle-ci prend donc quelques minutes ; les suivantes sont rapides.

### Sous Windows (MinGW)

```bat
compiler.bat                   :: compile, lance les tests, puis le jeu
compiler.bat ma_grille.txt     :: idem, en proposant ma_grille.txt dans le menu
compiler.bat --sans-lancer     :: compile et lance les tests, sans lancer le jeu
```

> Vérifiez au début de `compiler.bat` que la variable `MINGW` pointe vers votre installation de MinGW.

### Avec CMake directement (toutes plateformes)

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/tests_jeu_de_la_vie        # tests
./build/jeu_de_la_vie              # jeu
```

## Commandes en jeu

| Entrée                 | Action                                          |
|------------------------|-------------------------------------------------|
| Clic gauche            | Inverser la case (vivante ↔ morte)              |
| Clic gauche + glisser  | Dessiner ou effacer plusieurs cases             |
| `Espace`               | Pause / reprise                                 |
| `N`                    | Avancer d'une génération (en pause)             |
| `C`                    | Effacer la grille                               |
| `R`                    | Remplir aléatoirement (25 % de cellules vivantes) |
| `S`                    | Sauvegarder la grille                           |
| `Échap`                | Quitter                                         |

## Format des fichiers de grille

La première ligne donne la **hauteur** puis la **largeur**. Viennent ensuite les cases, ligne par
ligne : `1` pour une cellule vivante, `0` pour une cellule morte.

```
5 5
0 0 0 0 0
0 0 1 0 0
0 0 1 0 0
0 0 1 0 0
0 0 0 0 0
```

La touche `S` écrit dans le fichier chargé au démarrage, ou dans `grille_sauvegardee.txt`
si la grille a été créée depuis le menu.

## Architecture

Le code est séparé en deux parties :

- **`logique`**, une bibliothèque statique sans SFML, qui contient tout le jeu et peut être testée seule ;
- **l'interface** : le menu, la fenêtre SFML et la boucle principale.

| Classe | Rôle |
|--------|------|
| `EtatCellule`, `CelluleVivante`, `CelluleMorte` | État d'une cellule (patron **État**) |
| `RegleEvolution`, `RegleConway`, `RegleParametrable` | Règle d'évolution (patron **Stratégie**) |
| `Cellule` | Case de la grille, propriétaire de son état |
| `Grille` | Cellules, voisinage torique, mise à jour en deux phases |
| `JeuDeLaVie` | Une grille et sa règle : évolution, stabilité |
| `LecteurFichier`, `ExportateurFichier` | Lecture et écriture des fichiers de grille |
| `TestJeuDeLaVie` | Exécution des tests d'évolution |
| `MenuDemarrage`, `ConfigurationPartie` | Menu console de lancement |
| `AffichageSFML`, `ActionsUtilisateur` | Fenêtre, dessin, souris et clavier |
| `Application` | Boucle principale, relie la logique et l'affichage |

### Points techniques

- **Pas de `new` ni de `delete`** : toute la mémoire dynamique est gérée par `std::unique_ptr`
  (propriété unique, transfert avec `std::move`).
- **Copie profonde** des cellules : chaque copie de grille crée de nouveaux états, si bien que
  deux grilles ne partagent jamais de données.
- **Mise à jour synchrone** : tous les nouveaux états sont calculés avant d'être appliqués.
- **Polymorphisme** : `Grille` applique une règle sans connaître sa classe réelle. Les règles
  personnalisées ont donc été ajoutées sans modifier `Grille`, `Cellule` ni `JeuDeLaVie`.

## Documentation

- **Dossier technique** : modèle mathématique, déroulement de l'exécution, algorithmes, complexité, justification des tests.
- **Documentation du code** : référence de chaque classe et méthode, techniques C++ employées (`unique_ptr`, copie et déplacement, RAII…).
- **Diagramme de classes** : `diagramme_classes.png` (source Mermaid : `diagramme_classes.mmd`).

## Structure du dépôt

```
├── CMakeLists.txt          compilation (SFML téléchargée automatiquement)
├── compiler.bat            compile, teste et lance le jeu (Windows)
├── grille_exemple.txt      grille 50 x 50 d'exemple
├── main.cpp                point d'entrée
├── *.h / *.cpp             classes du jeu
├── tests.cpp               tests unitaires
└── diagramme_classes.*     diagramme de classes
```
