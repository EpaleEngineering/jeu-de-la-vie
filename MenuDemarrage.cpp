#include "MenuDemarrage.h"
#include <iostream>
#include <random>
#include "LecteurFichier.h"

MenuDemarrage::MenuDemarrage(const std::string& cheminParDefaut) : cheminParDefaut(cheminParDefaut) {}

std::string MenuDemarrage::demanderTexte(const std::string& question, const std::string& defaut) const {
    std::cout << question << " [" << defaut << "] : ";
    std::string reponse;
    if (!std::getline(std::cin, reponse) || reponse.empty()) {
        return defaut; // Entrée seule = valeur par défaut
    }
    return reponse;
}

int MenuDemarrage::demanderEntier(const std::string& question, int min, int max, int defaut) const {
    while (true) {
        std::string reponse = demanderTexte(question, std::to_string(defaut));
        try {
            size_t lus = 0;
            int valeur = std::stoi(reponse, &lus);
            if (lus == reponse.size() && valeur >= min && valeur <= max) {
                return valeur;
            }
        } catch (const std::exception&) {
        }
        std::cout << "  -> entrez un nombre entre " << min << " et " << max << ".\n";
    }
}

std::set<int> MenuDemarrage::demanderVoisines(const std::string& question,
                                              const std::string& defaut) const {
    while (true) {
        std::string reponse = demanderTexte(question, defaut);
        std::set<int> voisines;
        bool valide = true;
        for (char c : reponse) {
            if (c >= '0' && c <= '8') {
                voisines.insert(c - '0');
            } else if (c != ' ' && c != ',') {
                valide = false;
            }
        }
        if (valide && reponse != "-") {
            return voisines;
        }
        if (reponse == "-") {
            return {}; // « - » = aucune valeur
        }
        std::cout << "  -> utilisez des chiffres de 0 a 8, par exemple 23 (ou - pour aucun).\n";
    }
}

Grille MenuDemarrage::choisirGrille(std::string& cheminFichier, bool& grilleVide) const {
    std::cout << "\n--- Grille ---\n"
              << "  1) Charger un fichier\n"
              << "  2) Grille vide\n"
              << "  3) Grille aleatoire\n";
    int choix = demanderEntier("Votre choix", 1, 3, 1);

    if (choix == 1) {
        while (true) {
            std::string chemin = demanderTexte("Fichier", cheminParDefaut);
            try {
                Grille grille = LecteurFichier().chargerGrille(chemin);
                cheminFichier = chemin;
                std::cout << "  -> grille " << grille.getLargeur() << " x " << grille.getHauteur()
                          << " chargee.\n";
                return grille;
            } catch (const std::exception& e) {
                std::cout << "  -> " << e.what() << "\n";
            }
        }
    }

    int largeur = demanderEntier("Largeur (nombre de colonnes)", 3, 300, 50);
    int hauteur = demanderEntier("Hauteur (nombre de lignes)", 3, 300, 50);
    Grille grille(largeur, hauteur);
    cheminFichier = "";

    if (choix == 2) {
        grilleVide = true;
    } else {
        int pourcentage = demanderEntier("Pourcentage de cellules vivantes", 0, 100, 25);
        std::mt19937 generateur(std::random_device{}());
        std::bernoulli_distribution vivante(pourcentage / 100.0);
        for (int y = 0; y < hauteur; y++) {
            for (int x = 0; x < largeur; x++) {
                if (vivante(generateur)) {
                    grille.getCellule(x, y).changerEtat(std::make_unique<CelluleVivante>());
                }
            }
        }
    }
    return grille;
}

std::unique_ptr<RegleEvolution> MenuDemarrage::choisirRegle() const {
    std::cout << "\n--- Regles ---\n"
              << "  1) Regles de base de Conway (naissance a 3, survie a 2 ou 3)\n"
              << "  2) Regles personnalisees\n";
    if (demanderEntier("Votre choix", 1, 2, 1) == 1) {
        return std::make_unique<RegleConway>();
    }

    std::cout << "Indiquez les nombres de voisines vivantes (chiffres de 0 a 8).\n"
              << "Exemples : HighLife = naissance 36 / survie 23, Seeds = naissance 2 / survie -\n";
    std::set<int> naissance = demanderVoisines("Une cellule morte nait avec", "3");
    std::set<int> survie = demanderVoisines("Une cellule vivante survit avec", "23");
    auto regle = std::make_unique<RegleParametrable>(naissance, survie);
    std::cout << "  -> regle " << regle->getNom() << "\n";
    return regle;
}

ConfigurationPartie MenuDemarrage::afficher() const {
    std::cout << "===== Jeu de la vie =====\n"
              << "(Entree seule = valeur entre crochets)\n";
    ConfigurationPartie config;
    bool grilleVide = false;
    config.grille = choisirGrille(config.cheminFichier, grilleVide);
    config.regle = choisirRegle();
    config.demarrerEnPause = grilleVide; // une grille vide : on dessine d'abord
    std::cout << std::endl;
    return config;
}
