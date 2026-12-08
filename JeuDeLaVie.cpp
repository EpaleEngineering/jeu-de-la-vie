#include "JeuDeLaVie.h"

JeuDeLaVie::JeuDeLaVie(std::unique_ptr<RegleEvolution> regle) : regle(std::move(regle)) {}

void JeuDeLaVie::initialiser(const Grille& depart) { grille = depart; }

void JeuDeLaVie::evoluer() { grille.mettreAJour(*regle); }

bool JeuDeLaVie::estStable() const {
    Grille suivante = grille;
    suivante.mettreAJour(*regle);
    return suivante.estIdentique(grille);
}

const Grille& JeuDeLaVie::getGrille() const { return grille; }
