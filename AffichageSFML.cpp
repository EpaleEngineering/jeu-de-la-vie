#include "AffichageSFML.h"

AffichageSFML::AffichageSFML(float tailleCellule) : tailleCellule(tailleCellule), etatDessine(true) {}

void AffichageSFML::initialiserFenetre(int largeur, int hauteur) {
    // Petite grille : on agrandit les cases pour avoir une fenêtre d'environ 600 px
    int plusGrandCote = largeur > hauteur ? largeur : hauteur;
    if (plusGrandCote * tailleCellule < 600.f) {
        tailleCellule = 600.f / plusGrandCote;
    }
    unsigned int l = static_cast<unsigned int>(largeur * tailleCellule);
    unsigned int h = static_cast<unsigned int>(hauteur * tailleCellule);
    fenetre.create(sf::VideoMode({l, h}), "Jeu de la vie", sf::Style::Titlebar | sf::Style::Close);
    fenetre.setFramerateLimit(60);
}

void AffichageSFML::afficherGrille(const Grille& grille) {
    fenetre.clear(sf::Color(58, 65, 80)); // le fond sert de quadrillage
    for (int y = 0; y < grille.getHauteur(); y++) {
        for (int x = 0; x < grille.getLargeur(); x++) {
            dessinerCellule(grille.getCellule(x, y), x, y);
        }
    }
    fenetre.display();
}

void AffichageSFML::dessinerCellule(const Cellule& cellule, int x, int y) {
    sf::RectangleShape carre({tailleCellule - 1.f, tailleCellule - 1.f});
    carre.setPosition({x * tailleCellule, y * tailleCellule});
    carre.setFillColor(cellule.getEtat().estVivante() ? sf::Color(74, 222, 128)
                                                      : sf::Color(30, 34, 43));
    fenetre.draw(carre);
}

void AffichageSFML::changerTitre(const std::string& titre) {
    fenetre.setTitle(sf::String::fromUtf8(titre.begin(), titre.end()));
}

bool AffichageSFML::caseSousSouris(sf::Vector2i position, const Grille& grille, int& x, int& y) const {
    if (position.x < 0 || position.y < 0) {
        return false;
    }
    x = static_cast<int>(position.x / tailleCellule);
    y = static_cast<int>(position.y / tailleCellule);
    return x < grille.getLargeur() && y < grille.getHauteur();
}

bool AffichageSFML::gererEvenements(const Grille& grille, ActionsUtilisateur& actions) {
    while (const std::optional evenement = fenetre.pollEvent()) {
        int x, y;
        if (evenement->is<sf::Event::Closed>()) {
            fermer();
        } else if (const auto* clic = evenement->getIf<sf::Event::MouseButtonPressed>()) {
            if (clic->button == sf::Mouse::Button::Left
                && caseSousSouris(clic->position, grille, x, y)) {
                // Le clic inverse la case ; en glissant, on pose le même état
                etatDessine = !grille.getCellule(x, y).getEtat().estVivante();
                actions.cellulesDessinees.push_back({x, y, etatDessine});
            }
        } else if (const auto* mouvement = evenement->getIf<sf::Event::MouseMoved>()) {
            if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left)
                && caseSousSouris(mouvement->position, grille, x, y)) {
                actions.cellulesDessinees.push_back({x, y, etatDessine});
            }
        } else if (const auto* touche = evenement->getIf<sf::Event::KeyPressed>()) {
            switch (touche->code) {
                case sf::Keyboard::Key::Escape: fermer(); break;
                case sf::Keyboard::Key::Space:  actions.basculerPause = true; break;
                case sf::Keyboard::Key::N:      actions.etape = true; break;
                case sf::Keyboard::Key::C:      actions.effacer = true; break;
                case sf::Keyboard::Key::R:      actions.aleatoire = true; break;
                case sf::Keyboard::Key::S:      actions.sauvegarder = true; break;
                default: break;
            }
        }
    }
    return fenetre.isOpen();
}

void AffichageSFML::fermer() {
    if (fenetre.isOpen()) {
        fenetre.close();
    }
}
