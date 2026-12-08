#include "EtatCellule.h"

bool CelluleVivante::estVivante() const { return true; }

bool CelluleMorte::estVivante() const { return false; }
