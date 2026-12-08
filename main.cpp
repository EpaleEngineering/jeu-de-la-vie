#include <iostream>
#include <string>
#include "Application.h"
#include "MenuDemarrage.h"

// Utilisation :
//   jeu_de_la_vie                 -> menu, fichier proposé : grille_exemple.txt
//   jeu_de_la_vie grille.txt      -> menu, fichier proposé : grille.txt
int main(int argc, char* argv[]) {
    try {
        MenuDemarrage menu(argc > 1 ? argv[1] : "grille_exemple.txt");
        Application application(menu.afficher());
        application.demarrer();
    } catch (const std::exception& e) {
        std::cerr << "Erreur : " << e.what() << std::endl;
        return 1;
    }
    return 0;
}
