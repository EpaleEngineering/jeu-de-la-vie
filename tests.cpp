#include <cstdio>
#include <iostream>
#include "ExportateurFichier.h"
#include "JeuDeLaVie.h"
#include "LecteurFichier.h"
#include "TestJeuDeLaVie.h"

// Crée une grille à partir de lignes de texte ('#' = vivante)
static Grille grilleDepuis(std::initializer_list<const char*> lignes) {
    int hauteur = (int)lignes.size();
    int largeur = (int)std::string(*lignes.begin()).size();
    Grille g(largeur, hauteur);
    int y = 0;
    for (const char* ligne : lignes) {
        for (int x = 0; x < largeur; x++) {
            if (ligne[x] == '#') {
                g.getCellule(x, y).changerEtat(std::make_unique<CelluleVivante>());
            }
        }
        y++;
    }
    return g;
}

static int echecs = 0;

static void verifier(bool ok, const char* nom) {
    std::cout << (ok ? "[OK]    " : "[ECHEC] ") << nom << std::endl;
    if (!ok) echecs++;
}

int main() {
    TestJeuDeLaVie test;

    Grille clignotantH = grilleDepuis({".....", ".....", ".###.", ".....", "....."});
    Grille clignotantV = grilleDepuis({".....", "..#..", "..#..", "..#..", "....."});
    verifier(test.executerTest(clignotantH, clignotantV, 1), "clignotant : 1 iteration");
    verifier(test.executerTest(clignotantH, clignotantH, 2), "clignotant : periode 2");

    Grille bloc = grilleDepuis({"....", ".##.", ".##.", "...."});
    verifier(test.executerTest(bloc, bloc, 5), "bloc : stable");

    Grille planeur = grilleDepuis({".#....", "..#...", "###...", "......", "......", "......"});
    Grille planeurDecale = grilleDepuis({"......", "..#...", "...#..", ".###..", "......", "......"});
    verifier(test.executerTest(planeur, planeurDecale, 4), "planeur : decale apres 4 iterations");

    Grille seule = grilleDepuis({"...", ".#.", "..."});
    verifier(test.executerTest(seule, Grille(3, 3), 1), "cellule isolee : meurt");

    // Grille torique : un clignotant à cheval sur le bord gauche/droit
    Grille bordH = grilleDepuis({".....", ".....", "##..#", ".....", "....."});
    Grille bordV = grilleDepuis({".....", "#....", "#....", "#....", "....."});
    verifier(test.executerTest(bordH, bordV, 1), "torique : clignotant sur le bord");

    // Grille torique : un planeur revient à sa place après 4 x 6 = 24 générations
    verifier(test.executerTest(planeur, planeur, 24), "torique : planeur fait le tour");

    // Règles personnalisées : B3/S23 doit se comporter exactement comme Conway
    {
        JeuDeLaVie perso(std::make_unique<RegleParametrable>(std::set<int>{3}, std::set<int>{2, 3}));
        perso.initialiser(planeur);
        for (int i = 0; i < 4; i++) perso.evoluer();
        verifier(perso.getGrille().estIdentique(planeurDecale), "regle perso B3/S23 = Conway");
    }
    // Seeds (B2/S) : aucune cellule ne survit, une morte naît avec 2 voisines
    {
        JeuDeLaVie seeds(std::make_unique<RegleParametrable>(std::set<int>{2}, std::set<int>{}));
        seeds.initialiser(grilleDepuis({".....", ".##..", ".....", "....."}));
        seeds.evoluer();
        verifier(seeds.getGrille().estIdentique(grilleDepuis({".##..", ".....", ".##..", "....."})),
                 "regle perso Seeds B2/S");
    }
    verifier(RegleParametrable({3, 6}, {2, 3}).getNom() == "B36/S23", "nom de regle B36/S23");

    JeuDeLaVie jeu;
    jeu.initialiser(bloc);
    verifier(jeu.estStable(), "estStable : bloc");
    jeu.initialiser(clignotantH);
    verifier(!jeu.estStable(), "estStable : clignotant");

    verifier(!test.comparerGrilles(Grille(3, 3), Grille(4, 3)), "tailles differentes");

    const char* chemin = "test_grille_tmp.txt";
    ExportateurFichier().sauvegarderGrille(planeur, chemin);
    Grille relue = LecteurFichier().chargerGrille(chemin);
    std::remove(chemin);
    verifier(test.comparerGrilles(planeur, relue), "sauvegarde puis lecture");

    std::cout << (echecs == 0 ? "Tous les tests passent." : "Des tests echouent.") << std::endl;
    return echecs == 0 ? 0 : 1;
}
