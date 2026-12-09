#include <iostream>
#include <string>
#include <vector>

using namespace std;

// Classe abstraite : ce que toutes les cellules ont en commun
class Cellule {
    protected:
        int etatActuelle; // 1 = vivante, 0 = morte

        // Règles du jeu (nombre de voisines vivantes)
        static const int nbVie = 3;        // une morte naît avec 3 voisines
        static const int nbSurvie = 2;     // une vivante survit à partir de 2 voisines
        static const int nbMortSurpop = 4; // une vivante meurt à partir de 4 voisines
        static const int nbMortSoli = 1;   // une vivante meurt avec 1 voisine ou moins

    public:
        Cellule(int etat) : etatActuelle(etat) {}
        virtual ~Cellule() {}

        int getEtat() const { return etatActuelle; }

        // Renvoie l'état à la génération suivante (1 ou 0)
        virtual int etatSuivant(int nbVoisines) const = 0;
};

class CelluleVivante : public Cellule
{
    public:
        CelluleVivante() : Cellule(1) {}

        int etatSuivant(int nbVoisines) const override {
            if (nbVoisines <= nbMortSoli || nbVoisines >= nbMortSurpop) {
                return 0; // meurt de solitude ou de surpopulation
            }
            return 1; // survit (entre nbSurvie et nbMortSurpop - 1 voisines)
        }
};

class CelluleMorte : public Cellule
{
    public:
        CelluleMorte() : Cellule(0) {}

        int etatSuivant(int nbVoisines) const override {
            if (nbVoisines == nbVie) {
                return 1; // naissance
            }
            return 0;
        }
};

// Grille : un tableau de tableau de pointeurs vers des cellules
class Tableau {
    private:
        int nbLignes;
        int nbColonnes;
        vector<vector<Cellule*>> grille;

    public:
        // Au départ, toutes les cellules sont mortes
        Tableau(int lignes, int colonnes) : nbLignes(lignes), nbColonnes(colonnes) {
            grille.resize(nbLignes);
            for (int i = 0; i < nbLignes; i++) {
                for (int j = 0; j < nbColonnes; j++) {
                    grille[i].push_back(new CelluleMorte());
                }
            }
        }

        ~Tableau() {
            for (int i = 0; i < nbLignes; i++) {
                for (int j = 0; j < nbColonnes; j++) {
                    delete grille[i][j];
                }
            }
        }

        // Copie interdite : deux tableaux libéreraient les mêmes cellules
        Tableau(const Tableau&) = delete;
        Tableau& operator=(const Tableau&) = delete;

        int getNbLignes() const { return nbLignes; }
        int getNbColonnes() const { return nbColonnes; }

        const Cellule* getCellule(int i, int j) const { return grille[i][j]; }

        // Remplace la cellule par une vivante (1) ou une morte (0)
        void setEtat(int i, int j, int etat) {
            if (grille[i][j]->getEtat() == etat) {
                return; // rien à changer
            }
            delete grille[i][j];
            if (etat == 1) {
                grille[i][j] = new CelluleVivante();
            } else {
                grille[i][j] = new CelluleMorte();
            }
        }

        void afficher() const {
            for (int i = 0; i < nbLignes; i++) {
                for (int j = 0; j < nbColonnes; j++) {
                    cout << (grille[i][j]->getEtat() == 1 ? "# " : ". ");
                }
                cout << endl;
            }
        }
};

// Copie des états de la grille : on compte les voisines sur la copie,
// pour que les changements en cours ne faussent pas le calcul
class Copie {
    private:
        vector<vector<int>> etats;

    public:
        Copie(const Tableau& tableau) {
            etats.resize(tableau.getNbLignes());
            for (int i = 0; i < tableau.getNbLignes(); i++) {
                for (int j = 0; j < tableau.getNbColonnes(); j++) {
                    etats[i].push_back(tableau.getCellule(i, j)->getEtat());
                }
            }
        }

        // Compte les vivantes parmi les 8 cellules autour de (ligne, colonne)
        int compterVoisines(int ligne, int colonne) const {
            int total = 0;
            for (int i = ligne - 1; i <= ligne + 1; i++) {
                for (int j = colonne - 1; j <= colonne + 1; j++) {
                    bool estElleMeme = (i == ligne && j == colonne);
                    bool dansGrille = (i >= 0 && i < (int)etats.size()
                                    && j >= 0 && j < (int)etats[i].size());
                    if (!estElleMeme && dansGrille) {
                        total += etats[i][j];
                    }
                }
            }
            return total;
        }
};

// Fait passer le tableau à la génération suivante
class ChangementEtat {
    public:
        void appliquer(Tableau& tableau) const {
            Copie copie(tableau);
            for (int i = 0; i < tableau.getNbLignes(); i++) {
                for (int j = 0; j < tableau.getNbColonnes(); j++) {
                    int voisines = copie.compterVoisines(i, j);
                    int nouvelEtat = tableau.getCellule(i, j)->etatSuivant(voisines);
                    tableau.setEtat(i, j, nouvelEtat);
                }
            }
        }
};

int main() {
    Tableau tableau(10, 20);
    ChangementEtat changement;

    // Planeur (se déplace en diagonale)
    tableau.setEtat(0, 1, 1);
    tableau.setEtat(1, 2, 1);
    tableau.setEtat(2, 0, 1);
    tableau.setEtat(2, 1, 1);
    tableau.setEtat(2, 2, 1);

    // Clignotant (oscille entre horizontal et vertical)
    tableau.setEtat(4, 14, 1);
    tableau.setEtat(4, 15, 1);
    tableau.setEtat(4, 16, 1);

    int generation = 0;
    string saisie;

    do {
        cout << endl << "Generation " << generation << endl;
        tableau.afficher();
        changement.appliquer(tableau);
        generation++;
        cout << "Entree = suivante, q = quitter : ";
    } while (getline(cin, saisie) && saisie != "q");

    return 0;
}
