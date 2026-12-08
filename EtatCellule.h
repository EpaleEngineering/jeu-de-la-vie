#ifndef ETATCELLULE_H
#define ETATCELLULE_H

// Classe abstraite : l'état d'une cellule (vivante ou morte)
class EtatCellule {
    public:
        virtual ~EtatCellule() {}
        virtual bool estVivante() const = 0;
};

class CelluleVivante : public EtatCellule {
    public:
        bool estVivante() const override;
};

class CelluleMorte : public EtatCellule {
    public:
        bool estVivante() const override;
};

#endif
