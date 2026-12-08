#include "Grille.h"

Grille::Grille(int largeur, int hauteur)
    : largeur(largeur), hauteur(hauteur),
      cellules(hauteur, std::vector<Cellule>(largeur)) {}

int Grille::getLargeur() const { return largeur; }

int Grille::getHauteur() const { return hauteur; }

Cellule& Grille::getCellule(int x, int y) { return cellules[y][x]; }

const Cellule& Grille::getCellule(int x, int y) const { return cellules[y][x]; }

int Grille::compterVoisinsVivants(int x, int y) const {
    int total = 0;
    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            if (dx == 0 && dy == 0) {
                continue; // la cellule elle-même
            }
            // Grille torique : en sortant d'un bord, on revient par le bord opposé
            // (+ largeur / + hauteur évite un modulo négatif quand on vaut -1)
            int vx = (x + dx + largeur) % largeur;
            int vy = (y + dy + hauteur) % hauteur;
            if (cellules[vy][vx].getEtat().estVivante()) {
                total++;
            }
        }
    }
    return total;
}

void Grille::mettreAJour(const RegleEvolution& regle) {
    // 1) on calcule tous les nouveaux états sans rien modifier...
    std::vector<std::vector<std::unique_ptr<EtatCellule>>> suivants(hauteur);
    for (int y = 0; y < hauteur; y++) {
        for (int x = 0; x < largeur; x++) {
            suivants[y].push_back(
                cellules[y][x].calculerEtatSuivant(regle, compterVoisinsVivants(x, y)));
        }
    }
    // 2) ...puis on les applique, pour que le calcul ne soit pas faussé
    for (int y = 0; y < hauteur; y++) {
        for (int x = 0; x < largeur; x++) {
            cellules[y][x].changerEtat(std::move(suivants[y][x]));
        }
    }
}

bool Grille::estIdentique(const Grille& autre) const {
    if (largeur != autre.largeur || hauteur != autre.hauteur) {
        return false;
    }
    for (int y = 0; y < hauteur; y++) {
        for (int x = 0; x < largeur; x++) {
            if (cellules[y][x].getEtat().estVivante()
                != autre.cellules[y][x].getEtat().estVivante()) {
                return false;
            }
        }
    }
    return true;
}
