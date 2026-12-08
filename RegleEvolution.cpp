#include "RegleEvolution.h"

std::unique_ptr<EtatCellule> RegleConway::calculerEtatSuivant(const EtatCellule& etat,
                                                              int voisins) const {
    bool vivante = etat.estVivante() ? (voisins == 2 || voisins == 3) : (voisins == 3);
    if (vivante) {
        return std::make_unique<CelluleVivante>();
    }
    return std::make_unique<CelluleMorte>();
}

std::string RegleConway::getNom() const { return "Conway B3/S23"; }

RegleParametrable::RegleParametrable(const std::set<int>& naissance, const std::set<int>& survie)
    : naissance(naissance), survie(survie) {}

std::unique_ptr<EtatCellule> RegleParametrable::calculerEtatSuivant(const EtatCellule& etat,
                                                                    int voisins) const {
    const std::set<int>& regle = etat.estVivante() ? survie : naissance;
    if (regle.count(voisins) > 0) {
        return std::make_unique<CelluleVivante>();
    }
    return std::make_unique<CelluleMorte>();
}

std::string RegleParametrable::getNom() const {
    std::string nom = "B";
    for (int n : naissance) nom += std::to_string(n);
    nom += "/S";
    for (int n : survie) nom += std::to_string(n);
    return nom;
}
