#ifndef AFFICHAGESFML_H
#define AFFICHAGESFML_H

#include <string>
#include <vector>
#include <SFML/Graphics.hpp>
#include "Grille.h"

// Ce que l'utilisateur a demandé pendant un tour de boucle
struct ActionsUtilisateur {
    struct CelluleDessinee {
        int x;
        int y;
        bool vivante;
    };
    std::vector<CelluleDessinee> cellulesDessinees; // clics et glissés de souris
    bool basculerPause = false; // Espace
    bool etape = false;         // N
    bool effacer = false;       // C
    bool aleatoire = false;     // R
    bool sauvegarder = false;   // S
};

// Affichage graphique : consulte la grille pour la dessiner
// et traduit la souris et le clavier en actions pour l'application
class AffichageSFML {
    private:
        sf::RenderWindow fenetre;
        float tailleCellule;
        bool etatDessine; // état posé pendant que la souris glisse

        // Case sous la souris ; renvoie false si on est hors de la grille
        bool caseSousSouris(sf::Vector2i position, const Grille& grille, int& x, int& y) const;

    public:
        AffichageSFML(float tailleCellule = 12.f);

        void initialiserFenetre(int largeur, int hauteur);
        void afficherGrille(const Grille& grille);
        void dessinerCellule(const Cellule& cellule, int x, int y);
        void changerTitre(const std::string& titre);

        // Traite les événements ; renvoie false quand la fenêtre est fermée
        bool gererEvenements(const Grille& grille, ActionsUtilisateur& actions);
        void fermer();
};

#endif
