#ifndef APPLICATION_H
#define APPLICATION_H

#include <string>
#include "AffichageSFML.h"
#include "JeuDeLaVie.h"
#include "MenuDemarrage.h"

// Relie la logique du jeu et l'affichage
class Application {
    private:
        std::string nomRegle; // déclaré avant jeu : lu avant que la règle y soit déplacée
        JeuDeLaVie jeu;
        AffichageSFML affichage;
        std::string cheminGrille; // fichier de sauvegarde (vide = grille_sauvegardee.txt)
        bool enPause;

        void appliquerActions(const ActionsUtilisateur& actions);
        void mettreAJourTitre();

    public:
        // Reçoit la grille et la règle choisies dans le menu de démarrage
        Application(ConfigurationPartie config);

        void demarrer();
        void executerBoucle();
};

#endif
