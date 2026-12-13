
#include <iostream>
#include <fstream>
#include <nlohmann/json.hpp>
#include "Manga.h"
#include "Bibliotheque.h"

using namespace std;
using json = nlohmann::json;

int main() {

    vector<Manga> liste;

    // Ouverture du fichier JSON
    ifstream fichier("mangas.json");

    if (!fichier.is_open()) {
        cerr << "Erreur : impossible d'ouvrir mangas.json" << endl;
        return 1;
    }

    json data = json::parse(fichier);

    // Lecture des mangas
    for (const auto& item : data["data"]) {

        int id = item["mal_id"].get<int>();
        string titre = item["title"].get<string>();
        int chapitres;

        if (item["chapters"].is_null()) {
            chapitres = -1;
        }
        else {
            chapitres = item["chapters"].get<int>();
        }

        double score = item["score"].get<double>();

        Manga m(id, titre, chapitres, score);
        liste.push_back(m);
    }

    fichier.close();

    Bibliotheque bibliotheque(liste);

    // Menu de triage
    int choix;

    do {
        cout << "----------MENU----------" << endl;
        cout << "1- Trier par id" << endl;
        cout << "2- Trier par chapitres" << endl;
        cout << "3- Trier par score" << endl;
        cout << "4- Quitter" << endl;

        cout << "Entrer votre choix(1-4):" << endl;
        cin >> choix;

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
                cout << "You successfully quitted!" << endl;
                break;

            default:
                cout << "Invalid choice!!" << endl;
        }

    } while (choix != 4);

    return 0;
}
