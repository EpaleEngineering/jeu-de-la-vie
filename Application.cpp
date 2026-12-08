#include "Application.h"
#include <iostream>
#include <random>
#include <SFML/System.hpp>
#include "ExportateurFichier.h"

Application::Application(ConfigurationPartie config)
    : nomRegle(config.regle->getNom()), jeu(std::move(config.regle)),
      cheminGrille(config.cheminFichier),
      enPause(config.demarrerEnPause) {
    jeu.initialiser(config.grille);
}

void Application::demarrer() {
    const Grille& grille = jeu.getGrille();
    affichage.initialiserFenetre(grille.getLargeur(), grille.getHauteur());
    mettreAJourTitre();

    std::cout << "Commandes : clic = dessiner, Espace = pause, N = etape, "
                 "C = effacer, R = aleatoire, S = sauvegarder, Echap = quitter" << std::endl;
    executerBoucle();
}

void Application::executerBoucle() {
    const sf::Time pause = sf::milliseconds(100); // 10 générations par seconde
    sf::Clock horloge;

    while (true) {
        ActionsUtilisateur actions;
        if (!affichage.gererEvenements(jeu.getGrille(), actions)) {
            break;
        }
        appliquerActions(actions);

        // Une grille stable n'évolue plus : on la laisse affichée
        if (!enPause && horloge.getElapsedTime() >= pause && !jeu.estStable()) {
            jeu.evoluer();
            horloge.restart();
        }
        affichage.afficherGrille(jeu.getGrille());
    }
}

void Application::appliquerActions(const ActionsUtilisateur& actions) {
    const Grille& actuelle = jeu.getGrille();

    // Cellules dessinées à la souris : on modifie une copie puis on la redonne au jeu
    if (!actions.cellulesDessinees.empty()) {
        Grille modifiee = actuelle;
        for (const auto& c : actions.cellulesDessinees) {
            if (c.vivante) {
                modifiee.getCellule(c.x, c.y).changerEtat(std::make_unique<CelluleVivante>());
            } else {
                modifiee.getCellule(c.x, c.y).changerEtat(std::make_unique<CelluleMorte>());
            }
        }
        jeu.initialiser(modifiee);
    }

    if (actions.effacer) {
        jeu.initialiser(Grille(actuelle.getLargeur(), actuelle.getHauteur()));
    }

    if (actions.aleatoire) {
        static std::mt19937 generateur(std::random_device{}());
        std::bernoulli_distribution vivante(0.25); // 25 % de cellules vivantes
        Grille hasard(actuelle.getLargeur(), actuelle.getHauteur());
        for (int y = 0; y < hasard.getHauteur(); y++) {
            for (int x = 0; x < hasard.getLargeur(); x++) {
                if (vivante(generateur)) {
                    hasard.getCellule(x, y).changerEtat(std::make_unique<CelluleVivante>());
                }
            }
        }
        jeu.initialiser(hasard);
    }

    if (actions.basculerPause) {
        enPause = !enPause;
        mettreAJourTitre();
    }

    if (actions.etape && enPause) {
        jeu.evoluer();
    }

    if (actions.sauvegarder) {
        std::string chemin = cheminGrille.empty() ? "grille_sauvegardee.txt" : cheminGrille;
        try {
            ExportateurFichier().sauvegarderGrille(jeu.getGrille(), chemin);
            std::cout << "Grille sauvegardee dans " << chemin << std::endl;
            affichage.changerTitre("Jeu de la vie - sauvegardé");
        } catch (const std::exception& e) {
            std::cerr << "Erreur : " << e.what() << std::endl;
        }
    }
}

void Application::mettreAJourTitre() {
    affichage.changerTitre(enPause
        ? "Jeu de la vie - " + nomRegle + " - PAUSE"
        : "Jeu de la vie - " + nomRegle);
}
