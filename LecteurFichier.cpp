#include "LecteurFichier.h"
#include <fstream>
#include <stdexcept>

Grille LecteurFichier::chargerGrille(const std::string& chemin) const {
    std::ifstream fichier(chemin);
    if (!fichier) {
        throw std::runtime_error("Impossible d'ouvrir " + chemin);
    }

    int hauteur, largeur;
    if (!(fichier >> hauteur >> largeur) || hauteur <= 0 || largeur <= 0) {
        throw std::runtime_error("Taille de grille invalide dans " + chemin);
    }

    Grille grille(largeur, hauteur);
    for (int y = 0; y < hauteur; y++) {
        for (int x = 0; x < largeur; x++) {
            int valeur;
            if (!(fichier >> valeur)) {
                throw std::runtime_error("Grille incomplete dans " + chemin);
            }
            if (valeur == 1) {
                grille.getCellule(x, y).changerEtat(std::make_unique<CelluleVivante>());
            }
        }
    }
    return grille;
}
