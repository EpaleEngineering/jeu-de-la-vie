#ifndef MENUDEMARRAGE_H
#define MENUDEMARRAGE_H

#include <memory>
#include <set>
#include <string>
#include "Grille.h"
#include "RegleEvolution.h"

// Ce que le joueur a choisi au lancement
struct ConfigurationPartie {
    Grille grille;
    std::unique_ptr<RegleEvolution> regle;
    std::string cheminFichier; // fichier utilisé par la touche S (vide = grille_sauvegardee.txt)
    bool demarrerEnPause = false;
};

// Menu en console affiché au lancement :
//   1) la grille : charger un fichier, ou une grille vide / aléatoire de la taille voulue
//   2) les règles : Conway, ou des règles personnalisées (naissance / survie)
class MenuDemarrage {
    private:
        std::string cheminParDefaut;

        std::string demanderTexte(const std::string& question, const std::string& defaut) const;
        int demanderEntier(const std::string& question, int min, int max, int defaut) const;
        // Lit une liste de chiffres de 0 à 8, par exemple « 23 » -> {2, 3}
        std::set<int> demanderVoisines(const std::string& question, const std::string& defaut) const;

        Grille choisirGrille(std::string& cheminFichier, bool& grilleVide) const;
        std::unique_ptr<RegleEvolution> choisirRegle() const;

    public:
        MenuDemarrage(const std::string& cheminParDefaut);

        ConfigurationPartie afficher() const;
};

#endif
