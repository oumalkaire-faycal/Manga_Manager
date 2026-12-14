
#ifndef MANGA_H
#define MANGA_H

#include <string>
#include <optional>

using namespace std;

class Manga {
private:
    int id;
    string titre;
    optional<int> chapitres;
    double score;

public:
    Manga(int i, string t, optional<int> c, double s);

    int getId() const;
    string getTitre() const;
    optional<int> getChapitres() const;
    double getScore() const;
};

#endif
