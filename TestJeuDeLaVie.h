#ifndef TESTJEUDELAVIE_H
#define TESTJEUDELAVIE_H

#include "Grille.h"

// Tests unitaires : on fait évoluer une grille et on compare au résultat attendu
class TestJeuDeLaVie {
    public:
        bool executerTest(const Grille& depart, const Grille& attendue, int iterations) const;
        bool comparerGrilles(const Grille& a, const Grille& b) const;
};

#endif
