
#ifndef BIBLIOTHEQUE_H
#define BIBLIOTHEQUE_H

#include "Manga.h"
#include <vector>

using namespace std;

class Bibliotheque {

private:
    vector<Manga> mangas;

public:
    Bibliotheque(const vector<Manga>& liste);

    void trierParId();
    void trierParChapitres();
    void trierParScore();
    void affichageTableau();
};

#endif
