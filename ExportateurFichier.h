#ifndef EXPORTATEURFICHIER_H
#define EXPORTATEURFICHIER_H

#include <string>
#include "Grille.h"

// Écrit une grille dans le même format que celui lu par LecteurFichier
class ExportateurFichier {
    public:
        void sauvegarderGrille(const Grille& grille, const std::string& chemin) const;
};

#endif
