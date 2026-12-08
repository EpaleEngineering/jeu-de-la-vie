#include "ExportateurFichier.h"
#include <fstream>
#include <stdexcept>

void ExportateurFichier::sauvegarderGrille(const Grille& grille,
                                           const std::string& chemin) const {
    std::ofstream fichier(chemin);
    if (!fichier) {
        throw std::runtime_error("Impossible d'ecrire " + chemin);
    }

    fichier << grille.getHauteur() << ' ' << grille.getLargeur() << '\n';
    for (int y = 0; y < grille.getHauteur(); y++) {
        for (int x = 0; x < grille.getLargeur(); x++) {
            if (x > 0) {
                fichier << ' ';
            }
            fichier << (grille.getCellule(x, y).getEtat().estVivante() ? 1 : 0);
        }
        fichier << '\n';
    }
}
