#ifndef GRILLE_H
#define GRILLE_H

#include <vector>
#include "Cellule.h"
#include "RegleEvolution.h"

// Grille de largeur x hauteur cellules, indexée par (x, y)
class Grille {
    private:
        int largeur;
        int hauteur;
        std::vector<std::vector<Cellule>> cellules; // cellules[y][x]

    public:
        Grille(int largeur = 0, int hauteur = 0); // toutes les cellules sont mortes

        int getLargeur() const;
        int getHauteur() const;

        Cellule& getCellule(int x, int y);
        const Cellule& getCellule(int x, int y) const;

        // Vivantes parmi les 8 cellules autour de (x, y) ; la grille est torique :
        // les bords opposés se touchent
        int compterVoisinsVivants(int x, int y) const;

        // Passe à la génération suivante (toutes les cellules en même temps)
        void mettreAJour(const RegleEvolution& regle);

        bool estIdentique(const Grille& autre) const;
};

#endif
