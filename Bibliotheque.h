
#ifndef BIBLIOTHEQUE_H
#define BIBLIOTHEQUE_H

#include "Manga.h"
#include <vector>
#include <string>

using namespace std;

class Bibliotheque {

private:
    vector<Manga> mangas;

public:
    Bibliotheque();
    Bibliotheque(const vector<Manga>& liste);

    void ajouterManga(const Manga& m);
    bool supprimerManga(int id);
    Manga* rechercherParTitre(const string& titre);

    void trierParId();
    void trierParChapitres();
    void trierParScore();

    void affichageTableau() const;

    void chargerDepuisJSON(const string& nomFichier);
};

#endif
