#ifndef LECTEURFICHIER_H
#define LECTEURFICHIER_H

#include <string>
#include "Grille.h"

// Lit une grille dans un fichier texte :
//   1re ligne : hauteur largeur
//   puis hauteur lignes de largeur valeurs (0 = morte, 1 = vivante)
class LecteurFichier {
    public:
        Grille chargerGrille(const std::string& chemin) const;
};

#endif
