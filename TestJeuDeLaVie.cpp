#include "TestJeuDeLaVie.h"
#include "JeuDeLaVie.h"

bool TestJeuDeLaVie::executerTest(const Grille& depart, const Grille& attendue,
                                  int iterations) const {
    JeuDeLaVie jeu;
    jeu.initialiser(depart);
    for (int i = 0; i < iterations; i++) {
        jeu.evoluer();
    }
    return comparerGrilles(jeu.getGrille(), attendue);
}

bool TestJeuDeLaVie::comparerGrilles(const Grille& a, const Grille& b) const {
    return a.estIdentique(b);
}
