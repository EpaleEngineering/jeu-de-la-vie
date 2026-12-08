#ifndef CELLULE_H
#define CELLULE_H

#include <memory>
#include "EtatCellule.h"
#include "RegleEvolution.h"

// Une case de la grille : elle possède son état (composition)
class Cellule {
    private:
        std::unique_ptr<EtatCellule> etat;

    public:
        Cellule(); // morte par défaut
        Cellule(const Cellule& autre);
        Cellule& operator=(const Cellule& autre);

        const EtatCellule& getEtat() const;
        void changerEtat(std::unique_ptr<EtatCellule> nouvelEtat);

        // Demande à la règle l'état de la génération suivante
        std::unique_ptr<EtatCellule> calculerEtatSuivant(const RegleEvolution& regle,
                                                         int voisins) const;
};

#endif
