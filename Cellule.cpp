#include "Cellule.h"

Cellule::Cellule() : etat(std::make_unique<CelluleMorte>()) {}

Cellule::Cellule(const Cellule& autre) : Cellule() {
    *this = autre;
}

Cellule& Cellule::operator=(const Cellule& autre) {
    // Chaque cellule possède son propre état : on en crée un nouveau
    if (autre.etat->estVivante()) {
        etat = std::make_unique<CelluleVivante>();
    } else {
        etat = std::make_unique<CelluleMorte>();
    }
    return *this;
}

const EtatCellule& Cellule::getEtat() const { return *etat; }

void Cellule::changerEtat(std::unique_ptr<EtatCellule> nouvelEtat) {
    etat = std::move(nouvelEtat);
}

std::unique_ptr<EtatCellule> Cellule::calculerEtatSuivant(const RegleEvolution& regle,
                                                          int voisins) const {
    return regle.calculerEtatSuivant(*etat, voisins);
}
