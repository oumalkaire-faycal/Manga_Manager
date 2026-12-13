
#include "Bibliotheque.h"
#include <iostream>
#include <iomanip>
#include <string>

using namespace std;

// Constructeur
Bibliotheque::Bibliotheque(const vector<Manga>& liste) {
    mangas = liste;
}

// Tri par ID
void Bibliotheque::trierParId() {
    for (int i = 0; i < mangas.size(); i++) {
        for (int j = i + 1; j < mangas.size(); j++) {
            if (mangas[i].getId() > mangas[j].getId()) {
                swap(mangas[i], mangas[j]);
            }
        }
    }
}

// Tri par chapitres
void Bibliotheque::trierParChapitres() {
    for (int i = 0; i < mangas.size(); i++) {
        for (int j = i + 1; j < mangas.size(); j++) {
            int chapI = mangas[i].getChapitres();
            int chapJ = mangas[j].getChapitres();

            if ((chapI == -1 && chapJ != -1) ||
                (chapI != -1 && chapJ != -1 && chapI > chapJ)) {
                swap(mangas[i], mangas[j]);
            }
        }
    }
}

// Tri par score
void Bibliotheque::trierParScore() {
    for (int i = 0; i < mangas.size(); i++) {
        for (int j = i + 1; j < mangas.size(); j++) {
            if (mangas[i].getScore() > mangas[j].getScore()) {
                swap(mangas[i], mangas[j]);
            }
        }
    }
}

// Affichage du tableau
void Bibliotheque::affichageTableau() {
    cout << left
         << setw(10) << "ID"
         << setw(50) << "TITRE"
         << setw(15) << "CHAPITRES"
         << setw(10) << "SCORE" << endl;

    cout << string(85, '-') << endl;

    for (const auto& m : mangas) {
        string titre = m.getTitre();

        if (titre.length() > 47) {
            titre = titre.substr(0, 47) + "...";
        }

        cout << left
             << setw(10) << m.getId()
             << setw(50) << titre
             << setw(15);

        if (m.getChapitres() == -1) {
            cout << "Inconnu";
        } else {
            cout << m.getChapitres();
        }

        cout << setw(10) << fixed << setprecision(2)
             << m.getScore() << endl;
    }

    cout << "\nNombre total de mangas : " << mangas.size() << endl;
}
