#ifndef REGLEEVOLUTION_H
#define REGLEEVOLUTION_H

#include <memory>
#include <set>
#include <string>
#include "EtatCellule.h"

// Classe abstraite : une règle qui donne l'état suivant d'une cellule
class RegleEvolution {
    public:
        virtual ~RegleEvolution() {}
        virtual std::unique_ptr<EtatCellule> calculerEtatSuivant(const EtatCellule& etat,
                                                                 int voisins) const = 0;
        virtual std::string getNom() const = 0;
};

// Règle de Conway : une morte naît avec 3 voisines,
// une vivante survit avec 2 ou 3 voisines
class RegleConway : public RegleEvolution {
    public:
        std::unique_ptr<EtatCellule> calculerEtatSuivant(const EtatCellule& etat,
                                                         int voisins) const override;
        std::string getNom() const override;
};

// Règle choisie par le joueur, notée « B.../S... » :
//   naissance = nombres de voisines qui font naître une cellule morte
//   survie    = nombres de voisines qui maintiennent une cellule vivante
// Exemple : HighLife = naissance {3, 6}, survie {2, 3} -> B36/S23
class RegleParametrable : public RegleEvolution {
    private:
        std::set<int> naissance;
        std::set<int> survie;

    public:
        RegleParametrable(const std::set<int>& naissance, const std::set<int>& survie);
        std::unique_ptr<EtatCellule> calculerEtatSuivant(const EtatCellule& etat,
                                                         int voisins) const override;
        std::string getNom() const override;
};

#endif
