#include "Application.h"
#include <iostream>

using namespace std;

Application::Application(const Bibliotheque& b) : bibliotheque(b) {
}

void Application::lancer() {
    int choix;

    do {
        cout << "\n===== MENU MANGA MANAGER =====" << endl;
        cout << "1. Trier par ID" << endl;
        cout << "2. Trier par chapitres" << endl;
        cout << "3. Trier par score" << endl;
        cout << "4. Quitter" << endl;
        cout << "Votre choix : ";

        if (!(cin >> choix)) {
            cout << "Saisie invalide ! Veuillez entrer un nombre." << endl;
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }
        

        switch (choix) {
            case 1:
                bibliotheque.trierParId();
                bibliotheque.affichageTableau();
                break;

            case 2:
                bibliotheque.trierParChapitres();
                bibliotheque.affichageTableau();
                break;

            case 3:
                bibliotheque.trierParScore();
                bibliotheque.affichageTableau();
                break;

            case 4:
                cout << "Au revoir !" << endl;
                break;

            default:
                cout << "Choix invalide !" << endl;
        }

    } while (choix != 4);
}