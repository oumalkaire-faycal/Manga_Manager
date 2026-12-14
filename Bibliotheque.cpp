
#include "Bibliotheque.h"
#include <iostream>
#include <iomanip>
#include <fstream>
#include <algorithm>
#include <nlohmann/json.hpp>

using namespace std;
using json = nlohmann::json;

// Constructeur vide
Bibliotheque::Bibliotheque() {
}

// Constructeur avec une liste de mangas
Bibliotheque::Bibliotheque(const vector<Manga>& liste)
    : mangas(liste) {
}

// Ajouter un manga
void Bibliotheque::ajouterManga(const Manga& m) {
    mangas.push_back(m);
}

// Supprimer un manga par son ID
bool Bibliotheque::supprimerManga(int id) {
    for (size_t i = 0; i < mangas.size(); i++) {
        if (mangas[i].getId() == id) {
            mangas.erase(mangas.begin() + i);
            return true;
        }
    }

    return false;
}

// Rechercher un manga par son titre
Manga* Bibliotheque::rechercherParTitre(const string& titre) {
    for (auto& m : mangas) {
        if (m.getTitre() == titre) {
            return &m;
        }
    }

    return nullptr;
}

// Tri par ID
void Bibliotheque::trierParId() {
    for (size_t i = 0; i < mangas.size(); i++) {
        for (size_t j = i + 1; j < mangas.size(); j++) {
            if (mangas[i].getId() > mangas[j].getId()) {
                swap(mangas[i], mangas[j]);
            }
        }
    }
}

// Tri par chapitres
void Bibliotheque::trierParChapitres() {
    for (size_t i = 0; i < mangas.size(); i++) {
        for (size_t j = i + 1; j < mangas.size(); j++) {

            optional<int> chapI = mangas[i].getChapitres();
            optional<int> chapJ = mangas[j].getChapitres();

            if ((!chapI && chapJ.has_value()) ||
                (chapI.has_value() && chapJ.has_value()
                 && chapI.value() > chapJ.value())) {

                swap(mangas[i], mangas[j]);
            }
        }
    }
}

// Tri par score
void Bibliotheque::trierParScore() {
    for (size_t i = 0; i < mangas.size(); i++) {
        for (size_t j = i + 1; j < mangas.size(); j++) {
            if (mangas[i].getScore() > mangas[j].getScore()) {
                swap(mangas[i], mangas[j]);
            }
        }
    }
}

// Affichage du tableau
void Bibliotheque::affichageTableau() const {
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

        if (m.getChapitres().has_value()) {
            cout << m.getChapitres().value();
        } else {
            cout << "Inconnu";
        }

        cout << setw(10) << fixed << setprecision(2)
             << m.getScore() << endl;
    }

    cout << "\nNombre total de mangas : " << mangas.size() << endl;
}

// Charger les mangas depuis un fichier JSON
void Bibliotheque::chargerDepuisJSON(const string& nomFichier) {
    ifstream fichier(nomFichier);

    if (!fichier.is_open()) {
        cerr << "Erreur : impossible d'ouvrir le fichier JSON." << endl;
        return;
    }

    try {
        json data = json::parse(fichier);

        mangas.clear();

        for (const auto& item : data["data"]) {
            int id = item["mal_id"].get<int>();
            string titre = item["title"].get<string>();

            optional<int> chapitres;

            if (item["chapters"].is_null()) {
                chapitres = nullopt;
            } else {
                chapitres = item["chapters"].get<int>();
            }

            double score = item["score"].get<double>();

            Manga m(id, titre, chapitres, score);
            mangas.push_back(m);
        }
    }
    catch (const json::parse_error& e) {
        cerr << "Erreur de format JSON : " << e.what() << endl;
    }

    fichier.close();
}
