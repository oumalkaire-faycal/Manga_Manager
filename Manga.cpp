
#include "Manga.h"

Manga::Manga(int i, string t, optional<int> c, double s)
    : id(i), titre(t), chapitres(c), score(s) {
}

int Manga::getId() const {
    return id;
}

string Manga::getTitre() const {
    return titre;
}

optional<int> Manga::getChapitres() const {
    return chapitres;
}

double Manga::getScore() const {
    return score;
}
