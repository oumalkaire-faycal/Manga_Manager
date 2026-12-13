#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <fstream>
#include <nlohmann/json.hpp>

using json = nlohmann::json;
using namespace std;

struct Manga {
    int id;
    string titre;
    int chapitres;
    double score;
};

void affichageTableau(const vector <Manga>& liste) {

    cout << left
         << setw(8) << "ID"
         << setw(38) << "Titre"
         << setw(10) << "Chap."
         << "Score\n";

    cout << string(66, '-') << "\n";

    for (const auto& m : liste) {

        string titreAffiche = (m.titre.size() > 35)
                              ? m.titre.substr(0, 32) + "..."
                              : m.titre;

        cout << left
             << setw(8) << m.id
             << setw(38) << titreAffiche
             << setw(10) << (m.chapitres < 0
                             ? string("?")
                             : to_string(m.chapitres))
             << fixed << setprecision(2)
             << m.score << "\n";
    }

    cout << "\nTotal charge : "
         << liste.size()
         << " mangas.\n";
}

int main() {

    vector<Manga> liste;

    // Ouverture du fichier JSON
    ifstream fichier("mangas.json");

    if (!fichier.is_open()) {
        cerr << "Erreur : impossible d'ouvrir mangas.json"
             << endl;
        return 1;
    }

    json data = json::parse(fichier);

    // Lecture des mangas
    for (const auto& item : data["data"]) {

        Manga m;

        m.id = item["mal_id"].get<int>();
        m.titre = item["title"].get<string>();

        if (item["chapters"].is_null()) {
            m.chapitres = -1;
        }
        else {
            m.chapitres = item["chapters"].get<int>();
        }

        m.score = item["score"].get<double>();

        liste.push_back(m);
    }

    fichier.close();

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
                // Triage par id
                for (int i = 0; i < liste.size(); i++) {
                    for (int j = i + 1; j < liste.size(); j++) {
                        if (liste[i].id > liste[j].id) {
                            swap(liste[i], liste[j]);
                        }
                    }
                }

                affichageTableau(liste);
                break;

            case 2:
                // Triage par chapitre
                for (int i = 0; i < liste.size(); i++) {
                    for (int j = i + 1; j < liste.size(); j++) {
                        if ((liste[i].chapitres != -1 &&
                             liste[j].chapitres != -1 &&
                             liste[i].chapitres > liste[j].chapitres) ||
                            (liste[i].chapitres == -1 &&
                             liste[j].chapitres != -1)) {

                            swap(liste[i], liste[j]);
                        }
                    }
                }

                affichageTableau(liste);
                break;

            case 3:
                // Triage par Score
                for (int i = 0; i < liste.size(); i++) {
                    for (int j = i + 1; j < liste.size(); j++) {
                        if (liste[i].score > liste[j].score) {
                            swap(liste[i], liste[j]);
                        }
                    }
                }

                affichageTableau(liste);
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
