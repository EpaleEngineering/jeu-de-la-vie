#ifndef JEUDELAVIE_H
#define JEUDELAVIE_H

#include <memory>
#include "Grille.h"
#include "RegleEvolution.h"

// Logique du jeu : une grille et la règle qui la fait évoluer
class JeuDeLaVie {
    private:
        Grille grille;
        std::unique_ptr<RegleEvolution> regle;

    public:
        // Par défaut, la règle de Conway
        JeuDeLaVie(std::unique_ptr<RegleEvolution> regle = std::make_unique<RegleConway>());

        void initialiser(const Grille& depart);
        void evoluer();

        // Vrai si la génération suivante est identique à l'actuelle
        bool estStable() const;

        const Grille& getGrille() const;
};

#endif
